#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "waitlist.h"

// Configurable waitlist file paths
static char waitlistPath[4096] = WAITLIST_FILE;
static char tempPath[4096] = "waitlist.tmp";

// Set custom waitlist file paths
int setWaitlistPath(const char *path) {

    if (path == NULL || path[0] == '\0' ||
        strlen(path) >= sizeof(tempPath) - 4) {

        return -1;
    }

    strcpy(waitlistPath, path);

    snprintf(tempPath, sizeof(tempPath),
             "%s.tmp", path);

    return 0;
}

// Head pointer of the linked list
static WaitlistNode *head = NULL;

// Add a passenger to the end of the waitlist
int addToWaitlist(Reservation *passenger) {

    WaitlistNode *current = head;

    // Prevent duplicate waitlist entries
    while (current != NULL) {

        if (current->passenger.flightNumber ==
                passenger->flightNumber &&
            current->passenger.seatNumber ==
                passenger->seatNumber &&
            strcmp(current->passenger.firstName,
                   passenger->firstName) == 0 &&
            strcmp(current->passenger.lastName,
                   passenger->lastName) == 0) {

            return 1;
        }

        current = current->next;
    }

    // Allocate memory for a new node
    WaitlistNode *newNode = malloc(sizeof(WaitlistNode));

    if (newNode == NULL) {
        return -1;
    }

    newNode->passenger = *passenger;
    newNode->next = NULL;

    // Add the first node
    if (head == NULL) {

        head = newNode;

    } else {

        current = head;

        // Find the last node
        while (current->next != NULL) {
            current = current->next;
        }

        current->next = newNode;
    }

    return 0;
}

// Display all passengers on the waitlist
void displayWaitlist(void) {

    WaitlistNode *current = head;

    int position = 1;

    printf("\n--- Passenger Waitlist ---\n");

    if (head == NULL) {

        printf("Waitlist is empty.\n");
        return;
    }

    while (current != NULL) {

        printf("%d. Flight %d | Seat %d | %s %s\n",
               position,
               current->passenger.flightNumber,
               current->passenger.seatNumber,
               current->passenger.firstName,
               current->passenger.lastName);

        current = current->next;

        position++;
    }
}

// Remove the first passenger waiting for a seat
int removeFromWaitlist(int flightNumber,
                       int seatNumber,
                       Reservation *passenger) {

    WaitlistNode *current = head;
    WaitlistNode *previous = NULL;

    while (current != NULL) {

        if (current->passenger.flightNumber == flightNumber &&
            current->passenger.seatNumber == seatNumber) {

            *passenger = current->passenger;

            if (previous == NULL) {

                head = current->next;

            } else {

                previous->next = current->next;
            }

            free(current);

            return 0;
        }

        previous = current;
        current = current->next;
    }

    return -1;
}

// Find the next passenger for an available seat
int processWaitlist(int flightNumber,
                    int seatNumber,
                    Reservation *passenger) {

    WaitlistNode *current = head;

    while (current != NULL) {

        if (current->passenger.flightNumber == flightNumber &&
            current->passenger.seatNumber == seatNumber) {

            *passenger = current->passenger;

            return 0;
        }

        current = current->next;
    }

    return -1;
}

// Free all dynamically allocated memory
void freeWaitlist(void) {

    WaitlistNode *current = head;

    while (current != NULL) {

        WaitlistNode *temporary = current;

        current = current->next;

        free(temporary);
    }

    head = NULL;
}

// Save all waitlist passengers to a file
int saveWaitlist(void) {

    FILE *file = fopen(tempPath, "w");

    if (file == NULL) {
        perror("Unable to save waitlist");
        return -1;
    }

    WaitlistNode *current = head;

    while (current != NULL) {

        if (fprintf(file, "%d %d %s %s\n",
                    current->passenger.flightNumber,
                    current->passenger.seatNumber,
                    current->passenger.firstName,
                    current->passenger.lastName) < 0) {

            fclose(file);
            remove(tempPath);
            return -1;
        }

        current = current->next;
    }

    if (fclose(file) != 0) {
        remove(tempPath);
        return -1;
    }

    // Replace the old file after saving successfully
    if (rename(tempPath, waitlistPath) != 0) {

        perror("Unable to replace waitlist file");
        remove(tempPath);
        return -1;
    }

    return 0;
}

// Load waitlist passengers from a file
int loadWaitlist(void) {

    FILE *file = fopen(waitlistPath, "r");

    if (file == NULL) {
        perror("Unable to open waitlist");
        return -1;
    }

    Reservation passenger = {0};

    int count = 0;
    int result;

    while ((result = fscanf(file, "%d %d %49s %49s",
                            &passenger.flightNumber,
                            &passenger.seatNumber,
                            passenger.firstName,
                            passenger.lastName)) == 4) {

        if (addToWaitlist(&passenger) != 0) {

            fclose(file);
            freeWaitlist();
            return -1;
        }

        count++;
    }

    if (result != EOF || ferror(file)) {

        fclose(file);
        freeWaitlist();
        return -1;
    }

    fclose(file);

    printf("Loaded %d waitlist passengers.\n", count);

    return 0;
}