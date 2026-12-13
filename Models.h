#ifndef MODELS_H
#define MODELS_H

#include <string>
using namespace std;

// Structure to represent a Passenger record
struct Passenger {
    int passengerID;
    string name;
    string flightNumber;
    int row;    // 1-indexed seat row
    int col;    // 1-indexed seat column
};

// Structure to represent a Flight with fixed capacity
struct Flight {
    string flightNumber;
    string destination;
    int rows;
    int cols;
};

// Structure to store state changes for Undo/Redo operations
struct ActionRecord {
    string actionType; // "BOOK" or "CANCEL"
    Passenger data;
};

#endif
