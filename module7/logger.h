#ifndef LOGGER_H
#define LOGGER_H

// Configure the log file
int setLogPath(const char *path);

// Write a message to the log file
void writeLog(const char *message);

#endif