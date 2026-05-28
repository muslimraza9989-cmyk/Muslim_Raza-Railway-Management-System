#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Train {
private:
    int trainNumber;
    string trainName;
    string route;
    int totalSeats;

public:
    Train(int num, string name, string rt, int seats) {
        trainNumber = num;
        trainName = name;
        route = rt;
        totalSeats = seats;
    }

    void displayTrainInfo() const {
        cout << "[Train #" << trainNumber << "] " << trainName 
             << " | Route: " << route << " | Available Seats: " << totalSeats << "\n";
    }

    int getTrainNumber() const { return trainNumber; }
    bool bookSeat() {
        if (totalSeats > 0) {
            totalSeats--;
            return true;
        }
        return false;
    }
};

//Node for custom Singly Linked List (Passenger Records) ---
struct PassengerNode {
    string passengerName;
    int ticketID;
    int assignedTrainNumber;
    PassengerNode* next;

    PassengerNode(string name, int id, int trainNum) {
        passengerName = name;
        ticketID = id;
        assignedTrainNumber = trainNum;
        next = NULL;
    }
};

// Management System Class ---
class RailwaySystem {
private:
    vector<Train> trains;       
    PassengerNode* head;        
    int nextTicketID;

public:
    RailwaySystem() {
        head = NULL; 
        nextTicketID = 1001;
        
        trains.push_back(Train(101, "Subak Kharam", "Lahore to Rawalpindi", 50));
        trains.push_back(Train(102, "Green Line", "Karachi to Islamabad", 120));
        trains.push_back(Train(103, "Shalimar Express", "Multan to Lahore", 80));
    }

    // Destructor to clean up Linked List memory allocation
    ~RailwaySystem() {
        PassengerNode* current = head;
        while (current != NULL) { 
            PassengerNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    void showAvailableTrains() const {
        cout << "\n=== Available Trains ===\n";
        // Using standard indexing loop for absolute compatibility
        for (size_t i = 0; i < trains.size(); i++) {
            trains[i].displayTrainInfo();
        }
        cout << "========================\n";
    }

    // Insertion at the end of the Linked List
    void bookTicket(string name, int trainNum) {
        for (size_t i = 0; i < trains.size(); i++) {
            if (trains[i].getTrainNumber() == trainNum) {
                if (trains[i].bookSeat()) {
                    PassengerNode* newPassenger = new PassengerNode(name, nextTicketID++, trainNum);
                    
                    if (head == NULL) { 
                        head = newPassenger;
                    } else {
                        PassengerNode* temp = head;
                        while (temp->next != NULL) { 
                            temp = temp->next;
                        }
                        temp->next = newPassenger;
                    }
                    cout << "\n? Ticket Booked Successfully! Ticket ID: " << newPassenger->ticketID << "\n";
                    return;
                } else {
                    cout << "\n? Booking Failed: No seats available on this train.\n";
                    return;
                }
            }
        }
        cout << "\n? Error: Train number not found.\n";
    }

    //  Linked List Traversal
    void displayBookings() const {
        cout << "\n=== Active Passenger Bookings ===\n";
        if (head == NULL) { 
            cout << "No active bookings found.\n";
            return;
        }
        PassengerNode* temp = head;
        while (temp != NULL) { 
            cout << "Ticket ID: " << temp->ticketID 
                 << " | Passenger: " << temp->passengerName 
                 << " | Train No: " << temp->assignedTrainNumber << "\n";
            temp = temp->next;
        }
        cout << "=================================\n";
    }
};

// --- Main Menu Interface ---
int main() {
    RailwaySystem system;
    int choice;

    while (true) {
        cout << "\n--- RAILWAY MANAGEMENT SYSTEM ---\n";
        cout << "1. View Available Trains\n";
        cout << "2. Book a Ticket\n";
        cout << "3. View All Bookings\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 4) {
            cout << "Exiting system. Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1:
                system.showAvailableTrains();
                break;
            case 2: {
                string pName;
                int tNum;
                cout << "Enter Passenger Name: ";
                cin.ignore();
                getline(cin, pName);
                cout << "Enter Train Number: ";
                cin >> tNum;
                system.bookTicket(pName, tNum);
                break;
            }
            case 3:
                system.displayBookings();
                break;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    }
    return 0;
}
