#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include "reservation.h"
#include "database.h"
#include "hold.h"
#include "waitlist.h"
#include "logger.h"

#define PORT 8080
#define BUFFER_SIZE 1024

// Shared database and flight information
GDBM_FILE db;
Trip flights[MAX_FLIGHTS];

// Mutex for database protection
pthread_mutex_t dbMutex = PTHREAD_MUTEX_INITIALIZER;

// Handle each client in a separate thread
void *handleClient(void *arg) {

    int clientSocket = *(int *)arg;
    free(arg);

    char buffer[BUFFER_SIZE] = {0};
    char response[BUFFER_SIZE] = {0};

    printf("Client connected.\n");
    writeLog("Client connected");

    ssize_t bytesReceived = recv(
        clientSocket, buffer, BUFFER_SIZE - 1, 0
    );

    if (bytesReceived > 0) {

        int flightNumber;
        int seatNumber;
        unsigned long holdCode;
        const char *operation = NULL;
        int logFlight = 0, logSeat = 0;
        const char *outcome = "Invalid request";

        Reservation reservation = {0};
        Reservation existing = {0};

        // Lock database and hold information
        pthread_mutex_lock(&dbMutex);

        removeExpiredHolds();

        // WAITLIST: Add a passenger to the waiting list
if (sscanf(buffer, "WAITLIST %d %d %49s %49s",
           &reservation.flightNumber,
           &reservation.seatNumber,
           reservation.firstName,
           reservation.lastName) == 4) {
            operation = "WAITLIST";
            logFlight = reservation.flightNumber;
            logSeat = reservation.seatNumber;

    if (findFlight(flights,
                   reservation.flightNumber) == -1 ||
        reservation.seatNumber < 1 ||
        reservation.seatNumber > MAX_SEATS) {

        outcome = "Invalid flight or seat";
        snprintf(response, BUFFER_SIZE,
                 "Invalid flight or seat number.\n");

    } else if (readReservation(
                   db,
                   reservation.flightNumber,
                   reservation.seatNumber,
                   &existing) != 0) {

        outcome = "Seat not booked";
        snprintf(response, BUFFER_SIZE,
                 "Seat is not booked. Check availability first.\n");

    } else {

        int result = addToWaitlist(&reservation);

       if (result == 0) {

    // Save the updated waitlist
    if (saveWaitlist() == 0) {

        outcome = "Success";
        snprintf(response, BUFFER_SIZE,
                 "Passenger added to waitlist successfully!\n");

    } else {

        outcome = "Waitlist save failed";
        snprintf(response, BUFFER_SIZE,
                 "Passenger added in memory, "
                 "but failed to save waitlist.\n");
    }

    displayWaitlist();

        } else if (result == 1) {

            outcome = "Duplicate waitlist entry";
            snprintf(response, BUFFER_SIZE,
                     "Passenger is already on the waitlist.\n");

        } else {

            outcome = "Waitlist error";
            snprintf(response, BUFFER_SIZE,
                     "Unable to add passenger to waitlist.\n");
        }
    }

// HOLD: Temporarily hold a seat
        // HOLD: Temporarily hold a seat
        } else if (sscanf(buffer, "HOLD %d %d",
                          &flightNumber, &seatNumber) == 2) {
            operation = "HOLD";
            logFlight = flightNumber;
            logSeat = seatNumber;

            if (findFlight(flights, flightNumber) == -1 ||
                seatNumber < 1 ||
                seatNumber > MAX_SEATS) {

                outcome = "Invalid flight or seat";
                snprintf(response, BUFFER_SIZE,
                         "Invalid flight or seat number.\n");

            } else if (readReservation(
                           db, flightNumber,
                           seatNumber, &existing) == 0) {

                outcome = "Already booked";
                snprintf(response, BUFFER_SIZE,
                         "This seat is already booked.\n");

            } else if (isSeatHeld(flightNumber, seatNumber)) {

                outcome = "Already held";
                snprintf(response, BUFFER_SIZE,
                         "This seat is currently held.\n");

            } else {

                holdCode = holdSeat(flightNumber, seatNumber);

                if (holdCode != 0) {

                    outcome = "Success";
                    snprintf(response, BUFFER_SIZE,
                             "Seat held for %d seconds.\n"
                             "Hold code: %lu\n",
                             HOLD_SECONDS, holdCode);

                } else {

                    outcome = "Hold failed";
                    snprintf(response, BUFFER_SIZE,
                             "Unable to hold seat.\n");
                }
            }
        // CONFIRM: Confirm a held reservation
        } else if (sscanf(buffer,
                          "CONFIRM %d %d %lu %49s %49s",
                          &reservation.flightNumber,
                          &reservation.seatNumber,
                          &holdCode,
                          reservation.firstName,
                          reservation.lastName) == 5) {
            operation = "CONFIRM";
            logFlight = reservation.flightNumber;
            logSeat = reservation.seatNumber;

            if (findFlight(flights,
                           reservation.flightNumber) == -1 ||
                reservation.seatNumber < 1 ||
                reservation.seatNumber > MAX_SEATS) {

                outcome = "Invalid flight or seat";
                snprintf(response, BUFFER_SIZE,
                         "Invalid flight or seat number.\n");

            } else if (!validateHold(
                           reservation.flightNumber,
                           reservation.seatNumber,
                           holdCode)) {

                outcome = "Invalid or expired hold";
                snprintf(response, BUFFER_SIZE,
                         "Invalid or expired hold code.\n");

            } else {

                int result = createReservation(db, &reservation);

                if (result == 0) {

                    releaseHold(reservation.flightNumber,
                                reservation.seatNumber);

                    outcome = "Success";
                    snprintf(response, BUFFER_SIZE,
                             "Reservation confirmed successfully!\n");

                } else if (result == 1) {

                    releaseHold(reservation.flightNumber,
                                reservation.seatNumber);

                    outcome = "Already booked";
                    snprintf(response, BUFFER_SIZE,
                             "This seat is already booked.\n");

                } else {

                    outcome = "Database error";
                    snprintf(response, BUFFER_SIZE,
                             "Database error.\n");
                }
            }
        // BOOK: Book a seat directly
        } else if (sscanf(buffer,
                          "BOOK %d %d %49s %49s",
                          &reservation.flightNumber,
                          &reservation.seatNumber,
                          reservation.firstName,
                          reservation.lastName) == 4) {
            operation = "BOOK";
            logFlight = reservation.flightNumber;
            logSeat = reservation.seatNumber;

            if (findFlight(flights,
                           reservation.flightNumber) == -1 ||
                reservation.seatNumber < 1 ||
                reservation.seatNumber > MAX_SEATS) {

                outcome = "Invalid flight or seat";
                snprintf(response, BUFFER_SIZE,
                         "Invalid flight or seat number.\n");

            } else if (isSeatHeld(
                           reservation.flightNumber,
                           reservation.seatNumber)) {

                outcome = "Already held";
                snprintf(response, BUFFER_SIZE,
                         "This seat is currently held.\n");

            } else {

                int result = createReservation(db, &reservation);

                if (result == 0) {

                    outcome = "Success";
                    snprintf(response, BUFFER_SIZE,
                             "Reservation created successfully!\n");

                } else if (result == 1) {

                    outcome = "Already booked";
                    snprintf(response, BUFFER_SIZE,
                             "This seat is already booked.\n");

                } else {

                    outcome = "Database error";
                    snprintf(response, BUFFER_SIZE,
                             "Database error.\n");
                }
            }


                // CANCEL: Cancel a reservation and process waitlist
        } else if (sscanf(buffer, "CANCEL %d %d",
                          &flightNumber, &seatNumber) == 2) {
            operation = "CANCEL";
            logFlight = flightNumber;
            logSeat = seatNumber;

            if (findFlight(flights, flightNumber) == -1 ||
                seatNumber < 1 ||
                seatNumber > MAX_SEATS) {

                outcome = "Invalid flight or seat";
                snprintf(response, BUFFER_SIZE,
                         "Invalid flight or seat number.\n");

            } else if (readReservation(
                           db, flightNumber,
                           seatNumber, &existing) != 0) {

                outcome = "Not found";
                snprintf(response, BUFFER_SIZE,
                         "Reservation not found.\n");

            } else {

                // Find the first passenger on the waitlist
                if (processWaitlist(flightNumber,
                                    seatNumber,
                                    &reservation) == 0) {

                    // Transfer the seat to the next passenger
                    if (updateReservation(db, &reservation) == 0) {

                        removeFromWaitlist(flightNumber,
                   seatNumber,
                   &reservation);

                // Save the remaining waitlist passengers
                if (saveWaitlist() != 0) {

                    fprintf(stderr, "Failed to save updated waitlist.\n");

                    outcome = "Transfer succeeded; waitlist save failed";
                    snprintf(response, BUFFER_SIZE,
                        "Reservation transferred to %s %s, "
                         "but failed to save waitlist.\n",
             reservation.firstName,
             reservation.lastName);

            }else {

    outcome = "Success; waitlist promoted";
    snprintf(response, BUFFER_SIZE,
             "Reservation cancelled.\n"
             "Seat assigned to %s %s "
             "from the waitlist.\n",
             reservation.firstName,
             reservation.lastName);
}

displayWaitlist();
                    } else {

                        outcome = "Database error";
                        snprintf(response, BUFFER_SIZE,
                                 "Database error. "
                                 "Reservation transfer failed.\n");
                    }

                } else {

                    // Cancel normally if nobody is waiting
                    if (deleteReservation(db,
                                          flightNumber,
                                          seatNumber) == 0) {

                        outcome = "Success";
                        snprintf(response, BUFFER_SIZE,
                                 "Reservation cancelled successfully!\n");

                    } else {

                        outcome = "Cancellation failed";
                        snprintf(response, BUFFER_SIZE,
                                 "Unable to cancel reservation.\n");
                    }
                }
            }
        } else if (sscanf(buffer, "CHECK %d %d",
                          &flightNumber, &seatNumber) == 2) {
            operation = "CHECK";
            logFlight = flightNumber;
            logSeat = seatNumber;

            if (findFlight(flights, flightNumber) == -1 ||
                seatNumber < 1 ||
                seatNumber > MAX_SEATS) {

                outcome = "Invalid flight or seat";
                snprintf(response, BUFFER_SIZE,
                         "Invalid flight or seat number.\n");

            } else if (readReservation(
                           db, flightNumber,
                           seatNumber, &existing) == 0) {

                outcome = "Booked";
                snprintf(response, BUFFER_SIZE,
                         "Flight %d Seat %d is booked.\n",
                         flightNumber, seatNumber);

            } else if (isSeatHeld(flightNumber, seatNumber)) {

                outcome = "Held";
                snprintf(response, BUFFER_SIZE,
                         "Flight %d Seat %d is temporarily held.\n",
                         flightNumber, seatNumber);

            } else {

                outcome = "Available";
                snprintf(response, BUFFER_SIZE,
                         "Flight %d Seat %d is available.\n",
                         flightNumber, seatNumber);
            }

        } else {

            outcome = "Invalid request";
            snprintf(response, BUFFER_SIZE,
                     "Invalid request.\n");
        }

        // Log only operation, seat and a fixed outcome (no personal data).
        char activityLog[BUFFER_SIZE];
        if (operation != NULL) {
            snprintf(activityLog, sizeof(activityLog),
                     "%s Flight %d Seat %d - %s",
                     operation, logFlight, logSeat, outcome);
        } else {
            snprintf(activityLog, sizeof(activityLog), "Invalid request");
        }
        writeLog(activityLog);

        // Unlock database and hold information
        pthread_mutex_unlock(&dbMutex);

        // Send response to client
        send(clientSocket, response,
             strlen(response), MSG_NOSIGNAL);
    }

    close(clientSocket);

    printf("Client disconnected.\n");
    writeLog("Client disconnected");

    return NULL;
}

// Main server program

// Configure database and waitlist paths
int configureDataDirectory(const char *directory) {

    char dbPath[4096];
    char waitPath[4096];

    int dbLength = snprintf(dbPath, sizeof(dbPath),
                            "%s/reservations.db",
                            directory);

    int waitLength = snprintf(waitPath, sizeof(waitPath),
                              "%s/waitlist.txt",
                              directory);

    // Validate path lengths
    if (dbLength < 0 ||
        dbLength >= (int)sizeof(dbPath) ||
        waitLength < 0 ||
        waitLength >= (int)sizeof(waitPath)) {

        return -1;
    }

    if (setDatabasePath(dbPath) != 0 ||
        setWaitlistPath(waitPath) != 0) {

        return -1;
    }

    printf("Database path: %s\n", dbPath);
    printf("Waitlist path: %s\n", waitPath);

    return 0;
}
  // Display command-line usage information
void displayHelp(void) {

    printf("\nAirline Reservation Server\n");

    printf("\nUsage:\n");
    printf("  ./server [options]\n");

    printf("\nOptions:\n");
    printf("  --help              Display help information\n");
    printf("  --data-dir <path>   Set data directory\n");
    printf("  --port <number>     Set server port\n");
    printf("  --log <file>        Set log file\n");

    printf("\nDefault port: 8080\n");
    printf("Default data directory: current directory\n");
}
int main(int argc, char *argv[]) {

    // Set the default server port
    int serverPort = PORT;

    // Process command-line arguments
    for (int i = 1; i < argc; i++) {

        if (strcmp(argv[i], "--help") == 0) {

            displayHelp();
            return EXIT_SUCCESS;

        } else if (strcmp(argv[i], "--data-dir") == 0) {

            if (i + 1 >= argc) {

                fprintf(stderr, "Missing data directory.\n");
                return EXIT_FAILURE;
            }

            i++;

            if (configureDataDirectory(argv[i]) != 0) {

                fprintf(stderr, "Invalid data directory path.\n");
                return EXIT_FAILURE;
            }

        } else if (strcmp(argv[i], "--port") == 0) {

            if (i + 1 >= argc) {

                fprintf(stderr, "Missing port number.\n");
                return EXIT_FAILURE;
            }

            i++;

            char *end;
            long port = strtol(argv[i], &end, 10);

            // Validate the port number
            if (end == argv[i] || *end != '\0' ||
                port < 1 || port > 65535) {

                fprintf(stderr, "Invalid port number.\n");
                return EXIT_FAILURE;
            }

            serverPort = (int)port;

            } else if (strcmp(argv[i], "--log") == 0) {

    if (i + 1 >= argc) {

        fprintf(stderr, "Missing log file path.\n");
        return EXIT_FAILURE;
    }

    i++;

    if (setLogPath(argv[i]) != 0) {

        fprintf(stderr, "Invalid log file path.\n");
        return EXIT_FAILURE;
    }

    printf("Log file: %s\n", argv[i]);

        } else {

            fprintf(stderr,
                    "Unknown argument: %s\n", argv[i]);

            return EXIT_FAILURE;
        }
    }

    int serverSocket;

    struct sockaddr_in serverAddress = {0};

   initializeFlights(flights);
   initializeHolds();

    // Open shared database
    db = openDatabase();

    if (db == NULL) {
        return EXIT_FAILURE;
    }

    // Load saved waitlist passengers
    if (loadWaitlist() != 0) {
    fprintf(stderr, "Failed to load waitlist.\n");
    closeDatabase(db);
    return EXIT_FAILURE;
    }

displayWaitlist();

    // Create TCP socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0) {
        perror("Socket failed");
        closeDatabase(db);
        return EXIT_FAILURE;
    }

    int option = 1;

    setsockopt(serverSocket, SOL_SOCKET,
               SO_REUSEADDR, &option, sizeof(option));

    // Configure server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(serverPort);
    serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Bind socket
    if (bind(serverSocket,
             (struct sockaddr *)&serverAddress,
             sizeof(serverAddress)) < 0) {

        perror("Bind failed");
        close(serverSocket);
        closeDatabase(db);
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(serverSocket, 10) < 0) {

        perror("Listen failed");
        close(serverSocket);
        closeDatabase(db);
        return EXIT_FAILURE;
    }

    printf("Multithreaded Airline Reservation Server started.\n");
    printf("Listening on port %d...\n", serverPort);
    // Log server startup
char logMessage[BUFFER_SIZE];

snprintf(logMessage, sizeof(logMessage),
         "Server started on port %d", serverPort);

writeLog(logMessage);

    while (1) {

        // Allocate memory for client socket
        int *clientSocket = malloc(sizeof(int));

        if (clientSocket == NULL) {
            perror("Memory allocation failed");
            continue;
        }

        // Accept client connection
        *clientSocket = accept(serverSocket, NULL, NULL);

        if (*clientSocket < 0) {

            perror("Accept failed");
            free(clientSocket);
            continue;
        }

        pthread_t clientThread;

        // Create a new thread for each client
        if (pthread_create(&clientThread, NULL,
                           handleClient, clientSocket) != 0) {

            fprintf(stderr, "Thread creation failed.\n");

            close(*clientSocket);
            free(clientSocket);
            continue;
        }

        // Release thread resources automatically
        pthread_detach(clientThread);
    }

    return EXIT_SUCCESS;
}
