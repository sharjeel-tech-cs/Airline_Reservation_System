#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <iomanip>
#include "Models.h"
using namespace std;

// Node structure for Singly Linked List
struct BookingNode {
    Passenger data;
    BookingNode* next;

    BookingNode(Passenger p) {
        data = p;
        next = NULL;
    }
};

class BookingList {
private:
    BookingNode* head;

public:
    BookingList() {
        head = NULL;
    }

    // Destructor to safely free all dynamically allocated memory
    ~BookingList() {
        BookingNode* current = head;
        while (current != NULL) {
            BookingNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = NULL;
    }

    // Check if a Passenger ID already exists
    bool exists(int id) {
        BookingNode* temp = head;
        while (temp != NULL) {
            if (temp->data.passengerID == id) return true;
            temp = temp->next;
        }
        return false;
    }

    // Menu Option 1 (Core): Insert a new booking at the end of the Linked List
    void addBooking(Passenger p) {
        BookingNode* newNode = new BookingNode(p);
        if (head == NULL) {
            head = newNode;
            return;
        }
        BookingNode* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    // Menu Option 2 (Core): Remove booking by Passenger ID and return removed record
    bool removeBooking(int id, Passenger& removedPassenger) {
        if (head == NULL) return false;

        // If head node matches
        if (head->data.passengerID == id) {
            BookingNode* toDelete = head;
            removedPassenger = head->data;
            head = head->next;
            delete toDelete;
            return true;
        }

        // Traverse to find matching node
        BookingNode* current = head;
        while (current->next != NULL && current->next->data.passengerID != id) {
            current = current->next;
        }

        if (current->next == NULL) return false;

        BookingNode* toDelete = current->next;
        removedPassenger = toDelete->data;
        current->next = toDelete->next;
        delete toDelete;
        return true;
    }

    // Menu Option 7 (Extra): Display all bookings
    void displayAllBookings() {
        if (head == NULL) {
            cout << "\n[Info] No active bookings found in the system.\n";
            return;
        }

        cout << "\n=== ALL ACTIVE BOOKINGS ===\n";
        cout << left << setw(12) << "Pass. ID" 
             << setw(20) << "Name" 
             << setw(12) << "Flight" 
             << "Seat (Row, Col)\n";
        cout << "--------------------------------------------------------\n";

        BookingNode* temp = head;
        while (temp != NULL) {
            cout << left << setw(12) << temp->data.passengerID
                 << setw(20) << temp->data.name
                 << setw(12) << temp->data.flightNumber
                 << "Row " << temp->data.row << ", Col " << temp->data.col << "\n";
            temp = temp->next;
        }
    }

    // Search specific booking by Passenger ID
    void searchByID(int id) {
        BookingNode* temp = head;
        while (temp != NULL) {
            if (temp->data.passengerID == id) {
                cout << "\n[Booking Found]\n";
                cout << "Passenger ID : " << temp->data.passengerID << "\n";
                cout << "Name         : " << temp->data.name << "\n";
                cout << "Flight       : " << temp->data.flightNumber << "\n";
                cout << "Seat         : Row " << temp->data.row << ", Col " << temp->data.col << "\n";
                return;
            }
            temp = temp->next;
        }
        cout << "\n[Not Found] No booking matches Passenger ID " << id << ".\n";
    }
};

#endif
