#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"

// Configurable database file path
static char databasePath[4096] = DATABASE_FILE;

// Set a custom database file path
int setDatabasePath(const char *path) {

    if (path == NULL || path[0] == '\0' ||
        strlen(path) >= sizeof(databasePath)) {
        return -1;
    }

    strcpy(databasePath, path);

    return 0;
}

// Generate a unique key for each reservation
static datum createKey(int flightNumber, int seatNumber,
                       char keyBuffer[32]) {

    snprintf(keyBuffer, 32, "%d-%d",
             flightNumber, seatNumber);

    datum key;

    key.dptr = keyBuffer;
    key.dsize = strlen(keyBuffer);

    return key;
}

// Open or create the database
GDBM_FILE openDatabase(void) {

    GDBM_FILE db;

    db = gdbm_open(databasePath, 0,
               GDBM_WRCREAT, 0600, NULL);

    if (db == NULL) {
        printf("Unable to open database.\n");
    }

    return db;
}

// Close the database
void closeDatabase(GDBM_FILE db) {

    if (db != NULL) {
        gdbm_close(db);
    }
}

// CREATE: Add a new reservation
int createReservation(GDBM_FILE db,
                      Reservation *reservation) {

    char keyBuffer[32];

    datum key = createKey(reservation->flightNumber,
                          reservation->seatNumber,
                          keyBuffer);

    datum value;

    value.dptr = (char *)reservation;
    value.dsize = sizeof(Reservation);

    return gdbm_store(db, key, value, GDBM_INSERT);
}

// READ: Find an existing reservation
int readReservation(GDBM_FILE db, int flightNumber,
                    int seatNumber,
                    Reservation *reservation) {

    char keyBuffer[32];

    datum key = createKey(flightNumber,
                          seatNumber, keyBuffer);

    datum value = gdbm_fetch(db, key);

    if (value.dptr == NULL) {
        return -1;
    }

    if (value.dsize != sizeof(Reservation)) {
        free(value.dptr);
        return -1;
    }

    memcpy(reservation, value.dptr,
           sizeof(Reservation));

    free(value.dptr);

    return 0;
}

// UPDATE: Modify an existing reservation
int updateReservation(GDBM_FILE db,
                      Reservation *reservation) {

    char keyBuffer[32];

    datum key = createKey(reservation->flightNumber,
                          reservation->seatNumber,
                          keyBuffer);

    if (!gdbm_exists(db, key)) {
        return -1;
    }

    datum value;

    value.dptr = (char *)reservation;
    value.dsize = sizeof(Reservation);

    return gdbm_store(db, key, value, GDBM_REPLACE);
}

// DELETE: Remove a reservation
int deleteReservation(GDBM_FILE db,
                      int flightNumber,
                      int seatNumber) {

    char keyBuffer[32];

    datum key = createKey(flightNumber,
                          seatNumber, keyBuffer);

    return gdbm_delete(db, key);
}