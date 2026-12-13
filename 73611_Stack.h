#ifndef STACK_H
#define STACK_H

#include <iostream>
#include "Models.h"
using namespace std;

// Node structure for Linked Stack
struct StackNode {
    ActionRecord record;
    StackNode* next;

    StackNode(ActionRecord r) {
        record = r;
        next = NULL;
    }
};

class ActionStack {
private:
    StackNode* top;

public:
    ActionStack() {
        top = NULL;
    }

    // Destructor to safely release memory
    ~ActionStack() {
        clear();
    }

    bool isEmpty() {
        return top == NULL;
    }

    // Push a new action onto the top of the stack (LIFO)
    void push(ActionRecord r) {
        StackNode* newNode = new StackNode(r);
        newNode->next = top;
        top = newNode;
    }

    // Pop the most recent action from the top of the stack
    bool pop(ActionRecord& poppedRecord) {
        if (isEmpty()) return false;

        StackNode* temp = top;
        poppedRecord = top->record;
        top = top->next;
        delete temp;
        return true;
    }

    // Clear all records
    void clear() {
        while (!isEmpty()) {
            ActionRecord dummy;
            pop(dummy);
        }
    }

    // Menu Option 4: Show Recent Activity (Displays from top/latest to bottom)
    void showRecentActivity() {
        if (isEmpty()) {
            cout << "\n[Info] No recent activity recorded yet.\n";
            return;
        }

        cout << "\n=== RECENT ACTIVITY (LATEST FIRST) ===\n";
        StackNode* temp = top;
        int count = 1;
        while (temp != NULL) {
            cout << count++ << ". [" << temp->record.actionType << "] "
                 << "Passenger ID: " << temp->record.data.passengerID
                 << " | Name: " << temp->record.data.name
                 << " | Flight: " << temp->record.data.flightNumber
                 << " (Row " << temp->record.data.row << ", Col " << temp->record.data.col << ")\n";
            temp = temp->next;
        }
    }
};

#endif
