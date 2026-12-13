#include <stdio.h>
#include <time.h>
#include "hold.h"

// Array of temporary seat holds
static Hold holds[MAX_HOLDS];

// Generate unique hold codes during server runtime
static unsigned long nextHoldCode = 1000;

// Initialize all holds
void initializeHolds(void) {

    for (int i = 0; i < MAX_HOLDS; i++) {

        holds[i].isActive = 0;
    }
}

// Remove expired holds
void removeExpiredHolds(void) {

    time_t currentTime = time(NULL);

    for (int i = 0; i < MAX_HOLDS; i++) {

        if (holds[i].isActive == 1 &&
            currentTime >= holds[i].expirationTime) {

            holds[i].isActive = 0;
        }
    }
}

// Check whether a seat is currently held
int isSeatHeld(int flightNumber, int seatNumber) {

    removeExpiredHolds();

    for (int i = 0; i < MAX_HOLDS; i++) {

        if (holds[i].isActive == 1 &&
            holds[i].flightNumber == flightNumber &&
            holds[i].seatNumber == seatNumber) {

            return 1;
        }
    }

    return 0;
}

// Create a temporary seat hold
unsigned long holdSeat(int flightNumber, int seatNumber) {

    removeExpiredHolds();

    if (isSeatHeld(flightNumber, seatNumber)) {
        return 0;
    }

    for (int i = 0; i < MAX_HOLDS; i++) {

        if (holds[i].isActive == 0) {

            holds[i].flightNumber = flightNumber;
            holds[i].seatNumber = seatNumber;
            holds[i].isActive = 1;

            holds[i].holdCode = nextHoldCode++;

            holds[i].expirationTime =
                time(NULL) + HOLD_SECONDS;

            return holds[i].holdCode;
        }
    }

    return 0;
}

// Validate a hold before confirming a reservation
int validateHold(int flightNumber, int seatNumber,
                 unsigned long holdCode) {

    removeExpiredHolds();

    for (int i = 0; i < MAX_HOLDS; i++) {

        if (holds[i].isActive == 1 &&
            holds[i].flightNumber == flightNumber &&
            holds[i].seatNumber == seatNumber &&
            holds[i].holdCode == holdCode) {

            return 1;
        }
    }

    return 0;
}

// Release a seat hold
void releaseHold(int flightNumber, int seatNumber) {

    for (int i = 0; i < MAX_HOLDS; i++) {

        if (holds[i].isActive == 1 &&
            holds[i].flightNumber == flightNumber &&
            holds[i].seatNumber == seatNumber) {

            holds[i].isActive = 0;
            return;
        }
    }
}