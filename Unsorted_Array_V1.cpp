#include <iostream>
#include <string>
using namespace std;

struct ParkingSpace {
    string spaceID;
    string zone;
    string vehicleType;
    bool occupied;
    string vehicleNumber;
    int ticketID;
};

class UnsortedParkingArray {
private:
    ParkingSpace* spaces;
    int size;
    int capacity;
    int nextTicketID;

    void increaseCapacity() {
        capacity *= 2;
        ParkingSpace* newSpaces = new ParkingSpace[capacity];

        for (int i = 0; i < size; i++) {
            newSpaces[i] = spaces[i];
        }

        delete[] spaces;
        spaces = newSpaces;
    }

public:
    UnsortedParkingArray() {
        capacity = 100;
        size = 0;
        nextTicketID = 1001;
        spaces = new ParkingSpace[capacity];

        // Create an initial dataset of 50,000 parking spaces
        string zones[] = {"A", "B", "C", "D", "E"};
        string vehicleTypes[] = {"Car", "Bike", "Truck"};

        for (int i = 0; i < 50000; i++) {
            if (size == capacity) {
                increaseCapacity();
            }

            spaces[size].spaceID = "PS" + to_string(100001 + i);
            spaces[size].zone = zones[i % 5];
            spaces[size].vehicleType = vehicleTypes[i % 3];
            spaces[size].occupied = false;
            spaces[size].vehicleNumber = "";
            spaces[size].ticketID = 0;
            size++;
        }
    }

    ~UnsortedParkingArray() {
        delete[] spaces;
    }

    void addParkingSpace() {
        if (size == capacity) {
            increaseCapacity();
        }

        string id, zone, type;

        cout << "Enter parking space ID: ";
        cin >> id;

        for (int i = 0; i < size; i++) {
            if (spaces[i].spaceID == id) {
                cout << "This parking space ID already exists.\n";
                return;
            }
        }

        cout << "Enter zone: ";
        cin >> zone;
        cout << "Enter vehicle type (Car/Bike/Truck): ";
        cin >> type;

        spaces[size].spaceID = id;
        spaces[size].zone = zone;
        spaces[size].vehicleType = type;
        spaces[size].occupied = false;
        spaces[size].vehicleNumber = "";
        spaces[size].ticketID = 0;
        size++;

        cout << "Parking space added successfully.\n";
    }

    void searchAvailableSpace() {
        string zone, type;

        cout << "Enter zone: ";
        cin >> zone;
        cout << "Enter vehicle type (Car/Bike/Truck): ";
        cin >> type;

        // Linear search in the unsorted array
        for (int i = 0; i < size; i++) {
            if (spaces[i].zone == zone &&
                spaces[i].vehicleType == type &&
                !spaces[i].occupied) {

                cout << "\nAvailable parking space found:\n";
                cout << "Space ID: " << spaces[i].spaceID << endl;
                cout << "Zone: " << spaces[i].zone << endl;
                cout << "Vehicle type: " << spaces[i].vehicleType << endl;
                return;
            }
        }

        cout << "No available space found for this zone and vehicle type.\n";
    }

    void parkVehicle() {
        string zone, type, vehicleNumber;

        cout << "Enter parking zone: ";
        cin >> zone;
        cout << "Enter vehicle type (Car/Bike/Truck): ";
        cin >> type;
        cout << "Enter vehicle registration number: ";
        cin >> vehicleNumber;

        // Find the first available matching space
        for (int i = 0; i < size; i++) {
            if (spaces[i].zone == zone &&
                spaces[i].vehicleType == type &&
                !spaces[i].occupied) {

                spaces[i].occupied = true;
                spaces[i].vehicleNumber = vehicleNumber;
                spaces[i].ticketID = nextTicketID++;

                cout << "\nVehicle parked successfully.\n";
                cout << "Parking space: " << spaces[i].spaceID << endl;
                cout << "Ticket ID: " << spaces[i].ticketID << endl;
                return;
            }
        }

        cout << "No suitable parking space is currently available.\n";
    }

    void exitVehicle() {
        int ticket;

        cout << "Enter parking ticket ID: ";
        cin >> ticket;

        for (int i = 0; i < size; i++) {
            if (spaces[i].occupied && spaces[i].ticketID == ticket) {
                cout << "\nVehicle: " << spaces[i].vehicleNumber << endl;
                cout << "Parking space: " << spaces[i].spaceID << endl;

                spaces[i].occupied = false;
                spaces[i].vehicleNumber = "";
                spaces[i].ticketID = 0;

                cout << "Vehicle exit completed. Space is now available.\n";
                return;
            }
        }

        cout << "Invalid ticket ID or no active parking session found.\n";
    }

    void displaySummary() {
        int available = 0;
        int occupied = 0;

        for (int i = 0; i < size; i++) {
            if (spaces[i].occupied) {
                occupied++;
            } else {
                available++;
            }
        }

        cout << "\n----- PARKING SUMMARY -----\n";
        cout << "Total parking spaces: " << size << endl;
        cout << "Available spaces: " << available << endl;
        cout << "Occupied spaces: " << occupied << endl;
    }

    void displayAllSpaces() {
        int limit = size;

        if (limit > 20) {
            limit = 20;
            cout << "\nShowing first 20 spaces only.\n";
        }

        cout << "\nID\t\tZone\tType\tStatus\n";

        for (int i = 0; i < limit; i++) {
            cout << spaces[i].spaceID << "\t"
                 << spaces[i].zone << "\t"
                 << spaces[i].vehicleType << "\t"
                 << (spaces[i].occupied ? "Occupied" : "Available")
                 << endl;
        }
    }
};

int main() {
    UnsortedParkingArray parking;
    int choice;

    do {
        cout << "\n========== PARKSYNC ==========\n";
        cout << "1. Add parking space\n";
        cout << "2. Search available space\n";
        cout << "3. Park vehicle (entry)\n";
        cout << "4. Vehicle exit\n";
        cout << "5. Display parking summary\n";
        cout << "6. Display parking spaces\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            parking.addParkingSpace();
            break;
        case 2:
            parking.searchAvailableSpace();
            break;
        case 3:
            parking.parkVehicle();
            break;
        case 4:
            parking.exitVehicle();
            break;
        case 5:
            parking.displaySummary();
            break;
        case 6:
            parking.displayAllSpaces();
            break;
        case 0:
            cout << "Exiting ParkSync. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}
