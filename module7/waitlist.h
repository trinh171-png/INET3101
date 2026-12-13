#ifndef WAITLIST_H
#define WAITLIST_H

#include "reservation.h"
#include <stddef.h>
#define WAITLIST_FILE "waitlist.txt"


// Configure waitlist file path
int setWaitlistPath(const char *path);

// Linked list node
typedef struct WaitlistNode {

    Reservation passenger;

    struct WaitlistNode *next;

} WaitlistNode;

// Function declarations
int addToWaitlist(Reservation *passenger);

void displayWaitlist(void);

int removeFromWaitlist(int flightNumber,
                       int seatNumber,
                       Reservation *passenger);

int processWaitlist(int flightNumber,
                    int seatNumber,
                    Reservation *passenger);

void freeWaitlist(void);

// File persistence functions
int saveWaitlist(void);

int loadWaitlist(void);

#endif

