#ifndef DATABASE_H
#define DATABASE_H

#include <gdbm.h>
#include "reservation.h"

#define DATABASE_FILE "reservations.db"



// Configure database path
int setDatabasePath(const char *path);

// Open and close database
GDBM_FILE openDatabase(void);
void closeDatabase(GDBM_FILE db);

// CRUD operations
int createReservation(GDBM_FILE db, Reservation *reservation);

int readReservation(GDBM_FILE db, int flightNumber,
                    int seatNumber, Reservation *reservation);

int updateReservation(GDBM_FILE db, Reservation *reservation);

int deleteReservation(GDBM_FILE db, int flightNumber,
                      int seatNumber);

#endif