#ifndef HOLD_H
#define HOLD_H

#include <time.h>
#include "reservation.h"

#define HOLD_SECONDS 60
#define MAX_HOLDS (MAX_FLIGHTS * MAX_SEATS)

// Temporary seat hold structure
typedef struct {
    int flightNumber;
    int seatNumber;
    int isActive;
    unsigned long holdCode;
    time_t expirationTime;
} Hold;

// Function declarations
void initializeHolds(void);

void removeExpiredHolds(void);

int isSeatHeld(int flightNumber, int seatNumber);

unsigned long holdSeat(int flightNumber, int seatNumber);

int validateHold(int flightNumber, int seatNumber,
                 unsigned long holdCode);

void releaseHold(int flightNumber, int seatNumber);

#endif