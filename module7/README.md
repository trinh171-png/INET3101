# Airline Reservation System

**Course:** INET 3101 – C Programming  
**Project:** Module 7 – Capstone Project  
**Author:** Thanh Nam Trinh

## 1. Project Overview

The Airline Reservation System is a C application that allows users to book, view, update, and cancel flight reservations.

The system supports four flights, with 128 seats on each flight. It uses a GDBM database to store reservation records permanently.

The project includes a local reservation application, a multithreaded TCP server, and a TCP client.

## 2. Problem Statement

Airline reservation systems need to manage passenger information, seat availability, and flight reservations.

When multiple customers try to book the same seat at the same time, the system must prevent duplicate reservations. Reservation information must also be saved so that it is not lost when the program closes.

This project provides a simple solution using C programming, database operations, file I/O, TCP networking, and multithreading.

## 3. Features

- Display outbound and inbound flights.
- Check available seats.
- Create, read, update, and delete reservations.
- Store reservation records using GDBM.
- Display all reservations.
- Generate flight reports.
- Communicate using TCP sockets.
- Support multiple clients using threads.
- Prevent double booking using mutex synchronization.
- Hold a seat for 60 seconds.
- Confirm a reservation using a hold code.
- Manage passengers using a FIFO waitlist.
- Automatically assign cancelled seats to waiting passengers.
- Save and load waitlist information.
- Support command-line arguments.
- Record server activities in a log file.

## 4. Design and Architecture Details

### 4.1 System Architecture

The project contains three main applications:

- **Airline:** A local application that provides full CRUD operations and flight reports.
- **Server:** A multithreaded TCP server that processes reservation requests.
- **Client:** A TCP client that sends requests to the server and displays responses.

The client communicates with the server using TCP sockets. The server processes requests and accesses the GDBM database, hold system, waitlist, and logger.

### 4.2 Data Structures

The project uses C structures to organize information.

| Structure | Description |
|---|---|
| Seat | Stores seat information. |
| SeatMap | Contains an array of 128 seats. |
| Trip | Stores flight information and its seat map. |
| Reservation | Stores flight number, seat number, and passenger information. |
| WaitlistNode | Represents a passenger in the linked-list waitlist. |

Arrays are used to manage flights and seats. Pointers and dynamic memory allocation are used to manage the waitlist.

### 4.3 Flight Information

| Flight Number | Direction | Total Seats |
|---|---|---:|
| 101 | Outbound | 128 |
| 102 | Outbound | 128 |
| 201 | Inbound | 128 |
| 202 | Inbound | 128 |

The system supports a total of 512 seats.

### 4.4 Database Design

The project uses GNU Database Manager (GDBM) to store reservation records.

Each reservation uses a unique key containing the flight number and seat number.

For example, `101-15` represents Flight 101, Seat 15.

The database supports four CRUD operations:

| Operation | Function | Description |
|---|---|---|
| Create | createReservation() | Creates a new reservation. |
| Read | readReservation() | Retrieves an existing reservation. |
| Update | updateReservation() | Updates passenger information. |
| Delete | deleteReservation() | Removes a reservation. |

The database preserves reservation records after the application closes.

### 4.5 TCP Networking

The client and server communicate using TCP sockets.

The default server address is `127.0.0.1`, and the default port is `8080`.

The server supports the following commands:

| Command | Description |
|---|---|
| CHECK | Checks seat availability. |
| BOOK | Creates a reservation. |
| HOLD | Temporarily holds a seat. |
| CONFIRM | Confirms a held seat. |
| WAITLIST | Adds a passenger to the waitlist. |
| CANCEL | Cancels a reservation. |

### 4.6 Multithreading and Synchronization

The server uses POSIX threads to handle multiple clients.

A mutex protects shared reservation data during request processing. This helps prevent race conditions and duplicate bookings.

The logger also uses a separate mutex to protect log entries when multiple threads write to the log file.

### 4.7 Hold and Confirm

A customer can temporarily hold an available seat for 60 seconds.

The server generates a hold code that the customer uses to confirm the reservation.

If the hold expires before confirmation, the seat becomes available again.

### 4.8 Waitlist

The waitlist uses a linked list and follows the First In, First Out (FIFO) principle.

When a booked seat is cancelled through the server, the system attempts to assign the seat to the first passenger waiting for that seat.

Waitlist information is saved to a text file and loaded when the server starts.

### 4.9 Logging

The server records activities in a log file with timestamps.

Logged activities include server startup, client connections, disconnections, seat checks, bookings, cancellations, holds, confirmations, and waitlist requests.

Reservation activity logs do not include passenger names or hold codes.

## 5. Project Structure

| File | Description |
|---|---|
| main.c | Local reservation application. |
| reservation.c | Flight and seat management. |
| reservation.h | Reservation data structures and declarations. |
| database.c | GDBM database operations. |
| database.h | Database function declarations. |
| server.c | Multithreaded TCP server. |
| client.c | TCP client application. |
| hold.c | Temporary seat hold management. |
| hold.h | Hold function declarations. |
| waitlist.c | Linked-list waitlist and file operations. |
| waitlist.h | Waitlist structures and declarations. |
| logger.c | Thread-safe logging functions. |
| logger.h | Logger function declarations. |
| Makefile | Builds the applications. |
| README.md | Project documentation. |
| .gitignore | Excludes unnecessary files from Git. |

## 6. Requirements

The project was developed and tested using Ubuntu 24.04 on Windows Subsystem for Linux (WSL).

Required software:

- GCC compiler
- GNU Make
- GDBM development library
- POSIX threads
- Linux or WSL environment

Install the required packages:

    sudo apt update
    sudo apt install build-essential libgdbm-dev

## 7. Build Instructions

Compile all applications:

    make

The Makefile creates three executable files:

- airline
- server
- client

Remove compiled files:

    make clean

Rebuild the project:

    make clean
    make

## 8. Usage Instructions

### 8.1 Local Reservation Application

Run the local application:

    ./airline

The application provides the following menu:

    1. Display all flights
    2. Check available seats
    3. Book a seat
    4. View reservation
    5. Update reservation
    6. Cancel reservation
    7. View all reservations
    8. Generate report
    0. Exit

### 8.2 Start the Server

Create a data directory and an initial waitlist file:

    mkdir -p data
    touch data/waitlist.txt

Start the server:

    ./server --data-dir ./data --port 9090 --log ./data/server.log

### 8.3 Start the Client

Open another terminal and run:

    ./client --port 9090

The client provides the following menu:

    1. Check seat availability
    2. Book a seat
    3. Hold a seat
    4. Confirm reservation
    5. Join waitlist
    6. Cancel reservation
    0. Exit

### 8.4 Command-Line Arguments

Server options:

| Argument | Description |
|---|---|
| --help | Displays help information. |
| --data-dir | Specifies the data directory. |
| --port | Specifies the server port. |
| --log | Specifies the log file path. |

Client options:

| Argument | Description |
|---|---|
| --help | Displays help information. |
| --port | Specifies the server port. |

Display help information:

    ./server --help
    ./client --help

### 8.5 View Server Logs

    cat data/server.log

View the saved waitlist:

    cat data/waitlist.txt

## 9. Testing Results

The following tests were completed successfully during development and final testing.

| Test | Result |
|---|---|
| Display all flights | PASS |
| Check available seats | PASS |
| Create reservation | PASS |
| Read reservation | PASS |
| Update reservation | PASS |
| Delete reservation | PASS |
| Prevent duplicate booking | PASS |
| Database persistence | PASS |
| Generate flight reports | PASS |
| TCP communication | PASS |
| Hold and confirm reservation | PASS |
| Expired hold handling | PASS |
| Waitlist duplicate prevention | PASS |
| Automatic seat assignment | PASS |
| Waitlist persistence | PASS |
| Concurrent booking | PASS |
| Concurrent logging | PASS |
| Invalid command-line arguments | PASS |
| Makefile compilation | PASS |

During concurrent booking testing, two clients attempted to reserve the same seat. One reservation was created successfully, and the other request was rejected because the seat was already booked.

## 10. Course Concepts Applied

This project applies the following C programming concepts:

- Variables and data types
- Conditional statements and loops
- Functions and modular programming
- Arrays and structures
- Pointers
- Dynamic memory allocation
- Linked lists
- Abstract data types
- File input and output
- Database CRUD operations
- TCP socket programming
- Multithreading
- Mutex synchronization
- Command-line arguments
- Makefile compilation

## 11. Pros and Cons

### Pros

- Simple and easy-to-use command-line interface.
- Supports all four CRUD operations.
- Stores reservation information permanently.
- Supports multiple client connections.
- Prevents duplicate bookings during tested concurrent requests.
- Automatically manages waiting passengers.
- Uses modular source files for easier maintenance.
- Records server activities for troubleshooting.
- Provides simple compilation using Makefile.

### Cons

- Does not provide a graphical user interface.
- Does not support user authentication.
- Uses a fixed number of flights and seats.
- Temporary holds are lost when the server restarts.
- The server currently supports local network communication through the loopback address.
- The local application and server may use different database files.
- Local cancellations do not use the server's waitlist promotion process.
- Database and waitlist updates are not combined into a single atomic transaction.

## 12. Future Improvements

Future improvements could include:

- A graphical user interface.
- User accounts and authentication.
- Encrypted network communication.
- Dynamic flight management.
- Persistent seat holds.
- A shared database configuration for the local application and server.
- Improved transaction and error recovery.

## 13. Demo Video

Demo video link: To be added after recording.

## 14. Conclusion

This project demonstrates how C programming can be used to develop a practical airline reservation system.

The project combines data structures, database operations, file management, TCP networking, multithreading, and Linux system programming.

The system successfully completed the planned functional tests, including CRUD operations, concurrent booking, waitlist management, and activity logging.