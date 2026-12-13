/*
 * Course: Data Structures - BSCS 3-1 (Fall 2026)
 * Instructor: Dr Muhammad Sajid Qureshi
 * Project: Airline Reservation Management System
 * Group Members:
 *   1. Zulfiqar Gauhar (76579) - Linked List (Book, Cancel, Display/Search)
 *   2. Muhammad Anis Nawab (73611) - Stack (Undo, Recent Activity, Redo)
 *   3. Muhammad Sharjeel Khan (73925) [Leader] - Queue & 2D Array (Waiting List, Seat Map)
 */

#include <iostream>
#include <limits>
#include <cstdlib>
#include "Models.h"
#include "73925_SeatMap.h"
#include "76579_LinkedList.h"
#include "73925_Queue.h"
#include "73611_Stack.h"

using namespace std;

// Default Management Function 1: Show Option Menu
void showMenu() {
    cout << "\n=============================================\n";
    cout << "    AIRLINE RESERVATION MANAGEMENT SYSTEM    \n";
    cout << "=============================================\n";
    cout << "1.  Book Ticket\n";
    cout << "2.  Cancel Ticket\n";
    cout << "3.  Undo Last Action\n";
    cout << "4.  Show Recent Activity\n";
    cout << "5.  Join Waiting List\n";
    cout << "6.  Confirm Waiting Passenger\n";
    cout << "7.  Display All Bookings\n";
    cout << "8.  Redo Last Action\n";
    cout << "9.  Show Seat Map\n";
    cout << "10. Show Menu\n";
    cout << "11. Clear Screen\n";
    cout << "12. Exit\n";
    cout << "=============================================\n";
}

// Default Management Function 2: Clear Screen
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Helper to prevent infinite loops on invalid integer input
int getValidInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "[Invalid Input] Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    SeatMap seatMap;            // 2D Array
    BookingList bookings;       // Singly Linked List
    WaitingQueue waitingList;   // FIFO Queue
    ActionStack undoStack;      // LIFO Stack (History)
    ActionStack redoStack;      // LIFO Stack (Redo)

    int choice;
    showMenu();

    while (true) {
        choice = getValidInt("\nEnter Your Option: ");

        switch (choice) {
            // 1. Book Ticket (Zulfiqar Gauhar)
            case 1: {
                seatMap.displayFlights();
                Passenger p;
                p.passengerID = getValidInt("\nEnter Passenger ID: ");

                if (bookings.exists(p.passengerID)) {
                    cout << "[Error] Passenger ID " << p.passengerID << " already has an active booking!\n";
                    break;
                }

                cout << "Enter Passenger Name: ";
                getline(cin, p.name);

                cout << "Enter Flight Number (e.g., PK-301): ";
                getline(cin, p.flightNumber);

                if (seatMap.getFlightIndex(p.flightNumber) == -1) {
                    cout << "[Error] Invalid Flight Number!\n";
                    break;
                }

                if (seatMap.isFlightFull(p.flightNumber)) {
                    cout << "[Notice] Flight " << p.flightNumber << " is currently FULL!\n";
                    cout << "Please use Option 5 to add the passenger to the Waiting List.\n";
                    break;
                }

                seatMap.showSeatMap(p.flightNumber);
                p.row = getValidInt("Enter Seat Row: ");
                p.col = getValidInt("Enter Seat Column: ");

                if (seatMap.bookSeat(p.flightNumber, p.row, p.col)) {
                    bookings.addBooking(p);
                    ActionRecord rec;
                    rec.actionType = "BOOK";
                    rec.data = p;
                    undoStack.push(rec);
                    redoStack.clear();
                    cout << "[Success] Ticket booked for " << p.name << " on " << p.flightNumber << "!\n";
                } else {
                    cout << "[Error] Selected seat is either invalid or already booked.\n";
                }
                break;
            }

            // 2. Cancel Ticket (Zulfiqar Gauhar)
            case 2: {
                int id = getValidInt("\nEnter Passenger ID to cancel booking: ");
                Passenger removed;

                if (bookings.removeBooking(id, removed)) {
                    seatMap.freeSeat(removed.flightNumber, removed.row, removed.col);
                    ActionRecord rec;
                    rec.actionType = "CANCEL";
                    rec.data = removed;
                    undoStack.push(rec);
                    redoStack.clear();
                    cout << "[Success] Booking cancelled for " << removed.name 
                         << " (Flight: " << removed.flightNumber 
                         << ", Seat: Row " << removed.row << ", Col " << removed.col << ").\n";
                } else {
                    cout << "[Error] No booking found with Passenger ID " << id << ".\n";
                }
                break;
            }

            // 3. Undo Last Action (Muhammad Anis Nawab)
            case 3: {
                ActionRecord lastAction;
                if (!undoStack.pop(lastAction)) {
                    cout << "[Info] Nothing to undo.\n";
                    break;
                }

                if (lastAction.actionType == "BOOK") {
                    Passenger dummy;
                    bookings.removeBooking(lastAction.data.passengerID, dummy);
                    seatMap.freeSeat(lastAction.data.flightNumber, lastAction.data.row, lastAction.data.col);
                    redoStack.push(lastAction);
                    cout << "[Undo Success] Reversed booking for " << lastAction.data.name 
                         << " (ID: " << lastAction.data.passengerID << ").\n";
                } 
                else if (lastAction.actionType == "CANCEL") {
                    if (seatMap.bookSeat(lastAction.data.flightNumber, lastAction.data.row, lastAction.data.col)) {
                        bookings.addBooking(lastAction.data);
                        redoStack.push(lastAction);
                        cout << "[Undo Success] Restored cancelled ticket for " << lastAction.data.name 
                             << " (ID: " << lastAction.data.passengerID << ").\n";
                    } else {
                        cout << "[Undo Failed] Seat is no longer available to restore.\n";
                    }
                }
                break;
            }

            // 4. Show Recent Activity (Muhammad Anis Nawab)
            case 4: {
                undoStack.showRecentActivity();
                break;
            }

            // 5. Join Waiting List (Muhammad Sharjeel Khan)
            case 5: {
                seatMap.displayFlights();
                Passenger p;
                cout << "\nEnter Flight Number to join waiting list: ";
                getline(cin, p.flightNumber);

                if (seatMap.getFlightIndex(p.flightNumber) == -1) {
                    cout << "[Error] Invalid Flight Number!\n";
                    break;
                }

                if (!seatMap.isFlightFull(p.flightNumber)) {
                    cout << "[Info] Flight " << p.flightNumber << " still has available seats! "
                         << "You can book directly using Option 1.\n";
                    break;
                }

                p.passengerID = getValidInt("Enter Passenger ID: ");
                if (bookings.exists(p.passengerID)) {
                    cout << "[Error] Passenger ID already has an active booking.\n";
                    break;
                }

                cout << "Enter Passenger Name: ";
                getline(cin, p.name);
                p.row = 0;
                p.col = 0;

                waitingList.enqueue(p);
                cout << "[Success] " << p.name << " added to the waiting list for " << p.flightNumber << ".\n";
                waitingList.displayWaitingList();
                break;
            }

            // 6. Confirm Waiting Passenger (Muhammad Sharjeel Khan)
            case 6: {
                Passenger nextInLine;
                if (!waitingList.peek(nextInLine)) {
                    cout << "[Info] Waiting list is empty. No passengers to confirm.\n";
                    break;
                }

                int freeRow = 0, freeCol = 0;
                if (seatMap.getFirstFreeSeat(nextInLine.flightNumber, freeRow, freeCol)) {
                    waitingList.dequeue(nextInLine);
                    nextInLine.row = freeRow;
                    nextInLine.col = freeCol;

                    seatMap.bookSeat(nextInLine.flightNumber, freeRow, freeCol);
                    bookings.addBooking(nextInLine);
                    ActionRecord rec;
                    rec.actionType = "BOOK";
                    rec.data = nextInLine;
                    undoStack.push(rec);
                    redoStack.clear();

                    cout << "[Success] Waiting passenger " << nextInLine.name 
                         << " (ID: " << nextInLine.passengerID << ") confirmed on " 
                         << nextInLine.flightNumber << " at Row " << freeRow << ", Col " << freeCol << "!\n";
                } else {
                    cout << "[Notice] Flight " << nextInLine.flightNumber 
                         << " is still full. Cancel a booking first to free a seat.\n";
                }
                break;
            }

            // 7. Display All Bookings & Search by ID (Zulfiqar Gauhar)
            case 7: {
                cout << "\n1. Display All Bookings\n2. Search Booking by Passenger ID\n";
                int subChoice = getValidInt("Choose option: ");
                if (subChoice == 1) {
                    bookings.displayAllBookings();
                } else if (subChoice == 2) {
                    int searchID = getValidInt("Enter Passenger ID to search: ");
                    bookings.searchByID(searchID);
                } else {
                    cout << "[Error] Invalid sub-option.\n";
                }
                break;
            }

            // 8. Redo Last Action (Muhammad Anis Nawab)
            case 8: {
                ActionRecord redoAction;
                if (!redoStack.pop(redoAction)) {
                    cout << "[Info] Nothing to redo.\n";
                    break;
                }

                if (redoAction.actionType == "BOOK") {
                    if (seatMap.bookSeat(redoAction.data.flightNumber, redoAction.data.row, redoAction.data.col)) {
                        bookings.addBooking(redoAction.data);
                        undoStack.push(redoAction);
                        cout << "[Redo Success] Re-booked ticket for " << redoAction.data.name << ".\n";
                    } else {
                        cout << "[Redo Failed] Seat is already occupied.\n";
                    }
                } 
                else if (redoAction.actionType == "CANCEL") {
                    Passenger dummy;
                    if (bookings.removeBooking(redoAction.data.passengerID, dummy)) {
                        seatMap.freeSeat(redoAction.data.flightNumber, redoAction.data.row, redoAction.data.col);
                        undoStack.push(redoAction);
                        cout << "[Redo Success] Re-cancelled ticket for " << redoAction.data.name << ".\n";
                    }
                }
                break;
            }

            // 9. Show Seat Map (Muhammad Sharjeel Khan)
            case 9: {
                seatMap.displayFlights();
                string fNum;
                cout << "\nEnter Flight Number to view Seat Map: ";
                getline(cin, fNum);
                seatMap.showSeatMap(fNum);
                break;
            }

            // 10. Show Menu (Teamwork)
            case 10: {
                showMenu();
                break;
            }

            // 11. Clear Screen (Teamwork)
            case 11: {
                clearScreen();
                showMenu();
                break;
            }

            // 12. Exit (Teamwork)
            case 12: {
                cout << "\nSafely releasing allocated memory and exiting system. Goodbye!\n";
                return 0;
            }

            default:
                cout << "[Error] Invalid option! Please choose between 1 and 12.\n";
        }
    }

    return 0;
}
