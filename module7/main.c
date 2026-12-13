#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "reservation.h"
#include "database.h"

// Display the main menu
void displayMenu(void) {

    printf("\n====================================\n");
    printf("    AIRLINE RESERVATION SYSTEM\n");
    printf("====================================\n");
    printf("1. Display all flights\n");
    printf("2. Check available seats\n");
    printf("3. Book a seat\n");
    printf("4. View reservation\n");
    printf("5. Update reservation\n");
    printf("6. Cancel reservation\n");
    printf("7. View all reservations\n");
    printf("8. Generate report\n");
    printf("0. Exit\n");
    printf("====================================\n");
    printf("Enter your choice: ");
}

// Get and validate flight and seat numbers
int getFlightAndSeat(Trip flights[],
                     int *flightNumber,
                     int *seatNumber) {

    displayFlights(flights);

    printf("Enter flight number: ");

    if (scanf("%d", flightNumber) != 1) {
        return 0;
    }

    if (findFlight(flights, *flightNumber) == -1) {
        printf("Invalid flight number.\n");
        return 0;
    }

    printf("Enter seat number (1-128): ");

    if (scanf("%d", seatNumber) != 1) {
        return 0;
    }

    if (*seatNumber < 1 || *seatNumber > MAX_SEATS) {
        printf("Invalid seat number.\n");
        return 0;
    }

    return 1;
}

// Display reservation information
void displayReservation(Reservation reservation) {

    printf("\nFlight: %d\n", reservation.flightNumber);
    printf("Seat: %d\n", reservation.seatNumber);
    printf("Passenger: %s %s\n",
           reservation.firstName,
           reservation.lastName);
}

// Display available seats
void checkAvailableSeats(GDBM_FILE db, Trip flights[]) {

    int flightNumber;
    int available = 0;
    Reservation reservation;

    displayFlights(flights);

    printf("Enter flight number: ");

    if (scanf("%d", &flightNumber) != 1) {
        return;
    }

    if (findFlight(flights, flightNumber) == -1) {
        printf("Invalid flight number.\n");
        return;
    }

    printf("\nAvailable seats for Flight %d:\n",
           flightNumber);

    for (int i = 1; i <= MAX_SEATS; i++) {

        if (readReservation(db, flightNumber,
                            i, &reservation) != 0) {

            printf("%4d", i);
            available++;

            if (available % 8 == 0) {
                printf("\n");
            }
        }
    }

    printf("\nTotal available seats: %d\n", available);
}

// CREATE: Book a seat
void bookSeat(GDBM_FILE db, Trip flights[]) {

    Reservation reservation = {0};

    if (!getFlightAndSeat(flights,
                          &reservation.flightNumber,
                          &reservation.seatNumber)) {
        return;
    }

    printf("Enter first name: ");

    if (scanf("%49s", reservation.firstName) != 1) {
        return;
    }

    printf("Enter last name: ");

    if (scanf("%49s", reservation.lastName) != 1) {
        return;
    }

    int result = createReservation(db, &reservation);

    if (result == 0) {
        printf("\nReservation created successfully!\n");
        displayReservation(reservation);
    } else if (result == 1) {
        printf("This seat is already booked.\n");
    } else {
        printf("Database error. Booking failed.\n");
    }
}

// READ: View a reservation
void viewReservation(GDBM_FILE db, Trip flights[]) {

    int flightNumber;
    int seatNumber;
    Reservation reservation;

    if (!getFlightAndSeat(flights,
                          &flightNumber,
                          &seatNumber)) {
        return;
    }

    if (readReservation(db, flightNumber,
                        seatNumber, &reservation) == 0) {

        displayReservation(reservation);

    } else {
        printf("Reservation not found.\n");
    }
}

// UPDATE: Change passenger information
void editReservation(GDBM_FILE db, Trip flights[]) {

    Reservation reservation;

    if (!getFlightAndSeat(flights,
                          &reservation.flightNumber,
                          &reservation.seatNumber)) {
        return;
    }

    if (readReservation(db,
                        reservation.flightNumber,
                        reservation.seatNumber,
                        &reservation) != 0) {

        printf("Reservation not found.\n");
        return;
    }

    printf("\nCurrent reservation:\n");
    displayReservation(reservation);

    printf("Enter new first name: ");

    if (scanf("%49s", reservation.firstName) != 1) {
        return;
    }

    printf("Enter new last name: ");

    if (scanf("%49s", reservation.lastName) != 1) {
        return;
    }

    if (updateReservation(db, &reservation) == 0) {
        printf("Reservation updated successfully!\n");
    } else {
        printf("Unable to update reservation.\n");
    }
}

// DELETE: Cancel a reservation
void cancelReservation(GDBM_FILE db, Trip flights[]) {

    int flightNumber;
    int seatNumber;

    if (!getFlightAndSeat(flights,
                          &flightNumber,
                          &seatNumber)) {
        return;
    }

    if (deleteReservation(db, flightNumber,
                          seatNumber) == 0) {

        printf("Reservation cancelled successfully!\n");

    } else {
        printf("Unable to cancel reservation.\n");
    }
}

// Display all reservations
void viewAllReservations(GDBM_FILE db, Trip flights[]) {

    Reservation reservation;
    int count = 0;

    printf("\n--- All Reservations ---\n");

    for (int i = 0; i < MAX_FLIGHTS; i++) {

        for (int j = 1; j <= MAX_SEATS; j++) {

            if (readReservation(db,
                                flights[i].flightNumber,
                                j, &reservation) == 0) {

                displayReservation(reservation);
                count++;
            }
        }
    }

    printf("\nTotal reservations: %d\n", count);
}

// Generate a flight report
void generateReport(GDBM_FILE db, Trip flights[]) {

    Reservation reservation;

    printf("\n--- Flight Report ---\n");

    for (int i = 0; i < MAX_FLIGHTS; i++) {

        int booked = 0;

        for (int j = 1; j <= MAX_SEATS; j++) {

            if (readReservation(db,
                                flights[i].flightNumber,
                                j, &reservation) == 0) {
                booked++;
            }
        }

        printf("\nFlight %d - %s\n",
               flights[i].flightNumber,
               flights[i].direction);

        printf("Total seats: %d\n", MAX_SEATS);
        printf("Booked seats: %d\n", booked);
        printf("Available seats: %d\n",
               MAX_SEATS - booked);
    }
}

// Main program
int main(void) {

    Trip flights[MAX_FLIGHTS];
    int choice;

    initializeFlights(flights);

    GDBM_FILE db = openDatabase();

    if (db == NULL) {
        return EXIT_FAILURE;
    }

    do {

        displayMenu();

        if (scanf("%d", &choice) != 1) {

            printf("Invalid input.\n");
            closeDatabase(db);
            return EXIT_FAILURE;
        }

        switch (choice) {

            case 1:
                displayFlights(flights);
                break;

            case 2:
                checkAvailableSeats(db, flights);
                break;

            case 3:
                bookSeat(db, flights);
                break;

            case 4:
                viewReservation(db, flights);
                break;

            case 5:
                editReservation(db, flights);
                break;

            case 6:
                cancelReservation(db, flights);
                break;

            case 7:
                viewAllReservations(db, flights);
                break;

            case 8:
                generateReport(db, flights);
                break;

            case 0:
                printf("Thank you. Goodbye!\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);

    closeDatabase(db);

    return EXIT_SUCCESS;
}