#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include "Models.h"
using namespace std;

// Node structure for Linked Queue
struct QueueNode {
    Passenger data;
    QueueNode* next;

    QueueNode(Passenger p) {
        data = p;
        next = NULL;
    }
};

class WaitingQueue {
private:
    QueueNode* front;
    QueueNode* rear;

public:
    WaitingQueue() {
        front = NULL;
        rear = NULL;
    }

    // Destructor to free allocated memory
    ~WaitingQueue() {
        while (!isEmpty()) {
            Passenger dummy;
            dequeue(dummy);
        }
    }

    bool isEmpty() {
        return front == NULL;
    }

    // Menu Option 5: Join Waiting List (Enqueue at rear)
    void enqueue(Passenger p) {
        QueueNode* newNode = new QueueNode(p);
        if (rear == NULL) {
            front = rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }

    // Menu Option 6: Confirm Waiting Passenger (Dequeue from front - FIFO)
    bool dequeue(Passenger& confirmedPassenger) {
        if (isEmpty()) return false;

        QueueNode* temp = front;
        confirmedPassenger = front->data;
        front = front->next;

        if (front == NULL) {
            rear = NULL;
        }

        delete temp;
        return true;
    }

    // Helper: Peek at the front passenger without removing
    bool peek(Passenger& nextPassenger) {
        if (isEmpty()) return false;
        nextPassenger = front->data;
        return true;
    }

    // Display current waiting list
    void displayWaitingList() {
        if (isEmpty()) {
            cout << "[Info] The waiting list is currently empty.\n";
            return;
        }
        cout << "\n--- Current Waiting List (FIFO Order) ---\n";
        QueueNode* temp = front;
        int pos = 1;
        while (temp != NULL) {
            cout << pos++ << ". ID: " << temp->data.passengerID 
                 << " | Name: " << temp->data.name 
                 << " | Requested Flight: " << temp->data.flightNumber << "\n";
            temp = temp->next;
        }
    }
};

#endif
