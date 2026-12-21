#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>
#include <limits>
using namespace std;

bool readNumber(int& number) {
    string input;
    if (!(cin >> input))
        return false;

    istringstream stream(input);
    char extra;
    return (stream >> number) && !(stream >> extra);
}

struct ParkingSpace {
    string spaceID, zone, vehicleType, vehicleNumber;
    bool occupied;
    int ticketID;
    long long freeOrder = 0;
};

class UnsortedParkingArray {
private:
    ParkingSpace* spaces;
    int size, capacity;
    long long sequence = 0;
    int nextTicketID;
    int totalSpaces = 0;
    int parked = 0;
    int freeCount[15]{};

    int group(const string& zone, const string& type) {
        int index = (zone[0] - 'A') * 3;
        if (type == "Bike")
            index++;
        else if (type == "Truck")
            index += 2;
        return index;
    }

    void recordSpace(const ParkingSpace& s) {
        totalSpaces++;
        freeCount[group(s.zone, s.vehicleType)]++;
    }


    void increaseCapacity() {
        int newCapacity = capacity * 2;
        ParkingSpace* temp = new ParkingSpace[newCapacity];

        for (int i = 0; i < size; i++)
            temp[i] = spaces[i];

        delete[] spaces;
        spaces = temp;
        capacity = newCapacity;
    }

    void insert(const ParkingSpace& s) {
        if (size == capacity)
            increaseCapacity();

        recordSpace(s);
        spaces[size] = s;
        spaces[size].freeOrder = ++sequence;
        size++;
    }

    ParkingSpace* searchID(const string& id) {
        for (int i = 0; i < size; i++) {
            if (spaces[i].spaceID == id)
                return &spaces[i];
        }
        return nullptr;
    }

    bool validZone(const string& zone) {
        return zone.size() == 1 && zone[0] >= 'A' && zone[0] <= 'E';
    }

    bool validType(string type) {
        return type == "Car" || type == "Bike" ||
               type == "Truck";
    }

    bool findAvailable(const string& zone, const string& type,
                       ParkingSpace*& result) {
        // A smaller sequence number means the space has waited longer.
        result = nullptr;
        for (int i = 0; i < size; i++) {
            ParkingSpace& s = spaces[i];
            if (s.zone == zone && s.vehicleType == type && !s.occupied) {
                if (!result || s.freeOrder < result->freeOrder)
                    result = &s;
            }
        }
        return result != nullptr;
    }

    bool findTicket(int ticket, ParkingSpace*& result) {
        for (int i = 0; i < size; i++) {
            if (spaces[i].occupied && spaces[i].ticketID == ticket) {
                result = &spaces[i];
                return true;
            }
        }
        return false;
    }

public:
    UnsortedParkingArray() {
        size = 0;
        capacity = 100;
        spaces = new ParkingSpace[capacity];
        nextTicketID = 1001;

        string zones[] = {"A", "B", "C", "D", "E"};
        string types[] = {"Car", "Bike", "Truck"};

        for (int i = 0; i < 50000; i++) {
            ParkingSpace s;

            s.spaceID = "PS" + to_string(100001 + i);
            s.zone = zones[i % 5];
            s.vehicleType = types[i % 3];
            s.occupied = false;
            s.vehicleNumber = "";
            s.ticketID = 0;

            insert(s);
        }
    }

    ~UnsortedParkingArray() {
        delete[] spaces;
    }

    void addParkingSpace() {
        ParkingSpace s;

        cout << "Enter parking space ID: ";
        cin >> s.spaceID;

        if (searchID(s.spaceID)) {
            cout << "ID already exists.\n";
            return;
        }

        cout << "Enter zone: ";
        cin >> s.zone;
        if (!validZone(s.zone)) {
            cout << "Invalid zone. Use A to E.\n";
            return;
        }

        cout << "Enter vehicle type: ";
        cin >> s.vehicleType;

        if (!validType(s.vehicleType)) {
            cout << "Invalid vehicle type.\n";
            return;
        }

        s.occupied = false;
        s.vehicleNumber = "";
        s.ticketID = 0;

        insert(s);

        cout << "Parking space added successfully.\n";
    }

    // New V1.1 feature: Search by parking space ID
    void searchByID() {
        string id;

        cout << "Enter parking space ID: ";
        cin >> id;

        ParkingSpace* result = searchID(id);

        if (!result) {
            cout << "Parking space not found.\n";
            return;
        }

        cout << "\nParking space found!\n";
        cout << "ID: " << result->spaceID << endl;
        cout << "Zone: " << result->zone << endl;
        cout << "Vehicle type: "
             << result->vehicleType << endl;
        cout << "Status: "
             << (result->occupied ?
                 "Occupied" : "Available") << endl;
    }

    void searchAvailableSpace() {
        string zone, type;
        ParkingSpace* result = nullptr;

        cout << "Enter zone: ";
        cin >> zone;
        if (!validZone(zone)) {
            cout << "Invalid zone. Use A to E.\n";
            return;
        }

        cout << "Enter vehicle type: ";
        cin >> type;

        if (!validType(type)) {
            cout << "Invalid vehicle type.\n";
            return;
        }

        if (findAvailable(zone, type, result)) {
            cout << "Available space: "
                 << result->spaceID << endl;
        } else {
            cout << "No available space found.\n";
        }
    }

    void parkVehicle() {
        string zone, type, vehicle;
        ParkingSpace* result = nullptr;

        cout << "Enter parking zone: ";
        cin >> zone;
        if (!validZone(zone)) {
            cout << "Invalid zone. Use A to E.\n";
            return;
        }

        cout << "Enter vehicle type: ";
        cin >> type;

        if (!validType(type)) {
            cout << "Invalid vehicle type.\n";
            return;
        }

        cout << "Enter vehicle registration: ";
        if (!(cin >> vehicle))
            return;

        if (nextTicketID == numeric_limits<int>::max()) {
            cout << "Ticket limit reached.\n";
            return;
        }

        if (!findAvailable(zone, type, result)) {
            cout << "No suitable space available.\n";
            return;
        }

        parked++;
        freeCount[group(zone, type)]--;
        result->occupied = true;
        result->vehicleNumber = vehicle;
        result->ticketID = nextTicketID++;

        cout << "Vehicle parked successfully!\n";
        cout << "Space ID: " << result->spaceID << endl;
        cout << "Ticket ID: " << result->ticketID << endl;
    }

    void searchByTicket() {
        int ticket;
        ParkingSpace* result = nullptr;

        cout << "Enter ticket ID: ";
        if (!readNumber(ticket) || ticket <= 0) {
            cout << "Invalid ticket ID.\n";
            return;
        }

        if (!findTicket(ticket, result)) {
            cout << "Ticket not found.\n";
            return;
        }

        cout << "Space ID: " << result->spaceID << endl;
        cout << "Vehicle: " << result->vehicleNumber << endl;
        cout << "Zone: " << result->zone << endl;
    }

    void exitVehicle() {
        int ticket;
        ParkingSpace* result = nullptr;

        cout << "Enter ticket ID: ";
        if (!readNumber(ticket) || ticket <= 0) {
            cout << "Invalid ticket ID.\n";
            return;
        }

        if (!findTicket(ticket, result)) {
            cout << "Ticket not found.\n";
            return;
        }

        cout << "Vehicle: " << result->vehicleNumber << endl;
        cout << "Space: " << result->spaceID << endl;

        parked--;
        freeCount[group(result->zone, result->vehicleType)]++;
        result->occupied = false;
        result->vehicleNumber = "";
        result->ticketID = 0;
        result->freeOrder = ++sequence;

        cout << "Vehicle exit completed.\n";
    }

    void displayByZone() {
        cout << "Zone\tCar\tBike\tTruck\n";
        for (int i = 0; i < 5; i++) {
            cout << char('A' + i);
            for (int j = 0; j < 3; j++)
                cout << "\t" << freeCount[3 * i + j];
            cout << endl;
        }
    }

    void displaySummary() {
        int total = totalSpaces;
        int occupied = parked;
        int available = total - occupied;

        cout << "\n----- PARKING SUMMARY -----\n";
        cout << "Total spaces: " << total << endl;
        cout << "Available: " << available << endl;
        cout << "Occupied: " << occupied << endl;
    }

    void displayAllSpaces() {
        int shown = 0;

        cout << "\nID\t\tZone\tType\tStatus\n";
        for (int i = 0; i < size && i < 20; i++) {
            cout << spaces[i].spaceID << "\t"
                 << spaces[i].zone << "\t"
                 << spaces[i].vehicleType << "\t"
                 << (spaces[i].occupied ? "Occupied" : "Available") << endl;
            shown++;
        }

        cout << "Showing " << shown << " spaces.\n";
    }
};

int main() {
    UnsortedParkingArray parking;
    int choice;

    do {
        cout << "\n===== PARKSYNC UNSORTED ARRAY FINAL =====\n";
        cout << "1. Add parking space\n";
        cout << "2. Search available space\n";
        cout << "3. Park vehicle\n";
        cout << "4. Vehicle exit\n";
        cout << "5. Parking summary\n";
        cout << "6. Display parking spaces\n";
        cout << "7. Search by parking space ID\n";
        cout << "8. Search active ticket\n";
        cout << "9. Free spaces by zone\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if (!readNumber(choice)) {
            if (!cin)
                break;
            choice = -1;
            cout << "Invalid input.\n";
            continue;
        }

        switch (choice) {
            case 1: parking.addParkingSpace(); break;
            case 2: parking.searchAvailableSpace(); break;
            case 3: parking.parkVehicle(); break;
            case 4: parking.exitVehicle(); break;
            case 5: parking.displaySummary(); break;
            case 6: parking.displayAllSpaces(); break;
            case 7: parking.searchByID(); break;
            case 8: parking.searchByTicket(); break;
            case 9: parking.displayByZone(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}

