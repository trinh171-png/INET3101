#ifndef RESERVATION_H
#define RESERVATION_H

#define MAX_FLIGHTS 4
#define MAX_SEATS 128
#define MAX_NAME 50

// Structure for a seat
typedef struct {
    int seatNumber;
    int isAssigned;
    char firstName[MAX_NAME];
    char lastName[MAX_NAME];
} Seat;

// Structure for a seat map
typedef struct {
    Seat seats[MAX_SEATS];
} SeatMap;

// Structure for a flight
typedef struct {
    int flightNumber;
    char direction[20];
    SeatMap seatMap;
} Trip;

// Structure for a reservation
typedef struct {
    int flightNumber;
    int seatNumber;
    char firstName[MAX_NAME];
    char lastName[MAX_NAME];
} Reservation;

// Function prototypes
void initializeFlights(Trip flights[]);
void displayFlights(Trip flights[]);
int findFlight(Trip flights[], int flightNumber);

#endif