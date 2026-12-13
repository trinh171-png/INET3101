#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_NAME 50

// Display command-line usage information
void displayHelp(void) {

    printf("\nAirline Reservation Client\n");

    printf("\nUsage:\n");
    printf("  ./client [options]\n");

    printf("\nOptions:\n");
    printf("  --help          Display help information\n");
    printf("  --port <number> Set server port\n");

    printf("\nDefault port: 8080\n");
    printf("Server address: 127.0.0.1\n");
}

int main(int argc, char *argv[]) {

    // Set the default server port
    int serverPort = PORT;

    // Process command-line arguments
    for (int i = 1; i < argc; i++) {

        if (strcmp(argv[i], "--help") == 0) {

            displayHelp();
            return EXIT_SUCCESS;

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

        } else {

            fprintf(stderr,
                    "Unknown argument: %s\n", argv[i]);

            return EXIT_FAILURE;
        }
    }

    int clientSocket;
    int choice;
    int flightNumber;
    int seatNumber;

    unsigned long holdCode;

    char firstName[MAX_NAME];
    char lastName[MAX_NAME];

    char request[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    struct sockaddr_in serverAddress = {0};

    // Display client menu
    printf("\n--- Airline Reservation Client ---\n");
    printf("1. Check seat availability\n");
    printf("2. Book a seat\n");
    printf("3. Hold a seat\n");
    printf("4. Confirm reservation\n");
    printf("5. Join waitlist\n");
    printf("6. Cancel reservation\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1) {
        return EXIT_FAILURE;
    }

    if (choice == 0) {
        return EXIT_SUCCESS;
    }

    if (choice < 1 || choice > 6) {
        printf("Invalid choice.\n");
        return EXIT_FAILURE;
    }

    printf("Enter flight number: ");

    if (scanf("%d", &flightNumber) != 1) {
        return EXIT_FAILURE;
    }

    printf("Enter seat number: ");

    if (scanf("%d", &seatNumber) != 1) {
        return EXIT_FAILURE;
    }

    // Get hold code for confirmation
    if (choice == 4) {

        printf("Enter hold code: ");

        if (scanf("%lu", &holdCode) != 1) {
            return EXIT_FAILURE;
        }
    }

    // Get passenger information
    if (choice == 2 || choice == 4 || choice == 5) {

        printf("Enter first name: ");

        if (scanf("%49s", firstName) != 1) {
            return EXIT_FAILURE;
        }

        printf("Enter last name: ");

        if (scanf("%49s", lastName) != 1) {
            return EXIT_FAILURE;
        }
    }

    // Create client request
    switch (choice) {

        case 1:

            snprintf(request, BUFFER_SIZE,
                     "CHECK %d %d",
                     flightNumber, seatNumber);
            break;

        case 2:

            snprintf(request, BUFFER_SIZE,
                     "BOOK %d %d %s %s",
                     flightNumber, seatNumber,
                     firstName, lastName);
            break;

        case 3:

            snprintf(request, BUFFER_SIZE,
                     "HOLD %d %d",
                     flightNumber, seatNumber);
            break;

        case 4:

            snprintf(request, BUFFER_SIZE,
                     "CONFIRM %d %d %lu %s %s",
                     flightNumber, seatNumber,
                     holdCode, firstName, lastName);
            break;

        case 5:

            snprintf(request, BUFFER_SIZE,
                     "WAITLIST %d %d %s %s",
                     flightNumber, seatNumber,
                     firstName, lastName);
            break;

        case 6:

            snprintf(request, BUFFER_SIZE,
                     "CANCEL %d %d",
                     flightNumber, seatNumber);
            break;

        default:

            return EXIT_FAILURE;
    }

    // Create TCP socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket < 0) {

        perror("Socket failed");
        return EXIT_FAILURE;
    }

    // Configure server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(serverPort);

    inet_pton(AF_INET, "127.0.0.1",
              &serverAddress.sin_addr);

    // Connect to server
    if (connect(clientSocket,
                (struct sockaddr *)&serverAddress,
                sizeof(serverAddress)) < 0) {

        perror("Connection failed");
        close(clientSocket);
        return EXIT_FAILURE;
    }

    printf("\nConnected to server on port %d.\n",
           serverPort);

    // Send request
    if (send(clientSocket, request,
             strlen(request), MSG_NOSIGNAL) < 0) {

        perror("Send failed");
        close(clientSocket);
        return EXIT_FAILURE;
    }

    // Receive server response
    printf("\nServer response:\n");

    ssize_t bytesReceived;

    while ((bytesReceived = recv(
                clientSocket, response,
                BUFFER_SIZE - 1, 0)) > 0) {

        response[bytesReceived] = '\0';
        printf("%s", response);
    }

    if (bytesReceived < 0) {

        perror("Receive failed");
        close(clientSocket);
        return EXIT_FAILURE;
    }

    // Close connection
    close(clientSocket);

    return EXIT_SUCCESS;
}