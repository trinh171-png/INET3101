#include <stdio.h>
#include <string.h>
#include "reservation.h"

// Initialize flights and seats
void initializeFlights(Trip flights[]) {

    int flightNumbers[MAX_FLIGHTS] = {
        101, 102, 201, 202
    };

    for (int i = 0; i < MAX_FLIGHTS; i++) {

        flights[i].flightNumber = flightNumbers[i];

        if (i < 2) {
            strcpy(flights[i].direction, "Outbound");
        } else {
            strcpy(flights[i].direction, "Inbound");
        }

        for (int j = 0; j < MAX_SEATS; j++) {

            flights[i].seatMap.seats[j].seatNumber = j + 1;
            flights[i].seatMap.seats[j].isAssigned = 0;

            strcpy(flights[i].seatMap.seats[j].firstName, "");
            strcpy(flights[i].seatMap.seats[j].lastName, "");
        }
    }
}

// Display all flights
void displayFlights(Trip flights[]) {

    printf("\n--- Flight Information ---\n");

    for (int i = 0; i < MAX_FLIGHTS; i++) {

        printf("Flight %d - %s\n",
               flights[i].flightNumber,
               flights[i].direction);
    }
}

// Find a flight by flight number
int findFlight(Trip flights[], int flightNumber) {

    for (int i = 0; i < MAX_FLIGHTS; i++) {

        if (flights[i].flightNumber == flightNumber) {
            return i;
        }
    }

    return -1;
}