#ifndef SEATMAP_H
#define SEATMAP_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Maximum dimensions for the 2D Array seat map
const int MAX_FLIGHTS = 3;
const int MAX_ROWS = 5;
const int MAX_COLS = 4;

class SeatMap {
private:
    // 3D array representing 2D seat maps (rows x cols) for each flight
    int seats[MAX_FLIGHTS][MAX_ROWS][MAX_COLS];
    string flightCodes[MAX_FLIGHTS];
    string destinations[MAX_FLIGHTS];
    int flightRows[MAX_FLIGHTS];
    int flightCols[MAX_FLIGHTS];

public:
    SeatMap() {
        // Initialize 3 sample flights
        flightCodes[0] = "PK-301"; destinations[0] = "Islamabad -> Karachi"; flightRows[0] = 4; flightCols[0] = 4;
        flightCodes[1] = "PK-302"; destinations[1] = "Lahore -> Dubai";      flightRows[1] = 3; flightCols[1] = 4;
        flightCodes[2] = "PK-303"; destinations[2] = "Karachi -> London";    flightRows[2] = 5; flightCols[2] = 4;

        // Mark all seats as free (0) initially
        for (int f = 0; f < MAX_FLIGHTS; f++) {
            for (int r = 0; r < MAX_ROWS; r++) {
                for (int c = 0; c < MAX_COLS; c++) {
                    seats[f][r][c] = 0;
                }
            }
        }
    }

    // Helper: Find array index of a flight by its code
    int getFlightIndex(const string& flightNum) {
        for (int i = 0; i < MAX_FLIGHTS; i++) {
            if (flightCodes[i] == flightNum) return i;
        }
        return -1;
    }

    // Display available flights
    void displayFlights() {
        cout << "\n--- Available Flights ---\n";
        for (int i = 0; i < MAX_FLIGHTS; i++) {
            cout << "Flight: " << flightCodes[i] << " (" << destinations[i] 
                 << ") | Capacity: " << flightRows[i] * flightCols[i] << " seats\n";
        }
    }

    // Check if seat coordinates are valid and free
    bool isSeatAvailable(const string& flightNum, int row, int col) {
        int f = getFlightIndex(flightNum);
        if (f == -1) return false;
        if (row < 1 || row > flightRows[f] || col < 1 || col > flightCols[f]) return false;
        return seats[f][row - 1][col - 1] == 0;
    }

    // Check if a flight has zero free seats left
    bool isFlightFull(const string& flightNum) {
        int f = getFlightIndex(flightNum);
        if (f == -1) return false;
        for (int r = 0; r < flightRows[f]; r++) {
            for (int c = 0; c < flightCols[f]; c++) {
                if (seats[f][r][c] == 0) return false;
            }
        }
        return true;
    }

    // Find the first free seat (used when confirming a waiting list passenger)
    bool getFirstFreeSeat(const string& flightNum, int& freeRow, int& freeCol) {
        int f = getFlightIndex(flightNum);
        if (f == -1) return false;
        for (int r = 0; r < flightRows[f]; r++) {
            for (int c = 0; c < flightCols[f]; c++) {
                if (seats[f][r][c] == 0) {
                    freeRow = r + 1;
                    freeCol = c + 1;
                    return true;
                }
            }
        }
        return false;
    }

    // Book a specific seat (set to 1)
    bool bookSeat(const string& flightNum, int row, int col) {
        if (!isSeatAvailable(flightNum, row, col)) return false;
        int f = getFlightIndex(flightNum);
        seats[f][row - 1][col - 1] = 1;
        return true;
    }

    // Free a specific seat (set to 0)
    void freeSeat(const string& flightNum, int row, int col) {
        int f = getFlightIndex(flightNum);
        if (f != -1 && row >= 1 && row <= flightRows[f] && col >= 1 && col <= flightCols[f]) {
            seats[f][row - 1][col - 1] = 0;
        }
    }

    // Menu Option 9: Show 2D Seat Map of a flight
    void showSeatMap(const string& flightNum) {
        int f = getFlightIndex(flightNum);
        if (f == -1) {
            cout << "[Error] Flight not found!\n";
            return;
        }

        cout << "\n=== SEAT MAP FOR " << flightCodes[f] << " (" << destinations[f] << ") ===\n";
        cout << "Legend: [O] = Free Seat   [X] = Booked Seat\n\n";
        
        cout << "      ";
        for (int c = 1; c <= flightCols[f]; c++) {
            cout << "Col " << c << "  ";
        }
        cout << "\n";

        for (int r = 0; r < flightRows[f]; r++) {
            cout << "Row " << r + 1 << "  ";
            for (int c = 0; c < flightCols[f]; c++) {
                if (seats[f][r][c] == 0)
                    cout << "[O]    ";
                else
                    cout << "[X]    ";
            }
            cout << "\n";
        }
    }
};

#endif
