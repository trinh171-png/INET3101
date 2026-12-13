#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include "logger.h"

// Default log file path
static char logPath[4096] = "server.log";

// Mutex for thread-safe logging
static pthread_mutex_t logMutex =
    PTHREAD_MUTEX_INITIALIZER;

// Configure the log file
int setLogPath(const char *path) {

    if (path == NULL || path[0] == '\0' ||
        strlen(path) >= sizeof(logPath)) {

        return -1;
    }

    // Check if the log file can be opened
    FILE *file = fopen(path, "a");

    if (file == NULL) {

        perror("Unable to open log file");
        return -1;
    }

    if (fclose(file) != 0) {
        return -1;
    }

    strcpy(logPath, path);

    return 0;
}

// Write a message to the log file
void writeLog(const char *message) {

    if (message == NULL) {
        return;
    }

    // Lock the log file
    pthread_mutex_lock(&logMutex);

    FILE *file = fopen(logPath, "a");

    if (file == NULL) {

        perror("Unable to write log");

        pthread_mutex_unlock(&logMutex);

        return;
    }

    // Get the current date and time
    time_t currentTime = time(NULL);

    struct tm timeInfo;

    char timestamp[32];

    if (localtime_r(&currentTime, &timeInfo) == NULL ||
        strftime(timestamp, sizeof(timestamp),
                 "%Y-%m-%d %H:%M:%S",
                 &timeInfo) == 0) {

        strcpy(timestamp, "Unknown time");
    }

    // Write timestamp and message
    if (fprintf(file, "[%s] %s\n",
                timestamp, message) < 0) {

        fprintf(stderr, "Failed to write log.\n");
    }

    // Close the log file
    if (fclose(file) != 0) {

        perror("Unable to close log file");
    }

    // Unlock the log file
    pthread_mutex_unlock(&logMutex);
}