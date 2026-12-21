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
    ParkingSpace* next = nullptr;
    ParkingSpace* nextID = nullptr;
};

struct QueueNode {
    ParkingSpace* space;
    QueueNode* next;
};

struct Category {
    string key;
    QueueNode *front = nullptr, *rear = nullptr;
    Category* next = nullptr;
};

class ParkSyncHashQueue {
private:
    static const int TABLE_SIZE = 101;
    Category* table[TABLE_SIZE]{};
    ParkingSpace* spacesHead = nullptr;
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


    string makeKey(const string& zone, const string& type) {
        return zone + "|" + type;
    }

    int hashFunction(const string& key) {
        unsigned int hash = 0;
        for (unsigned char c : key)
            hash = (hash * 31 + c) % TABLE_SIZE;
        return hash;
    }

    Category* findCategory(const string& key) {
        Category* current = table[hashFunction(key)];
        while (current) {
            if (current->key == key)
                return current;
            current = current->next;
        }
        return nullptr;
    }

    Category* getCategory(const string& key) {
        Category* category = findCategory(key);
        if (category)
            return category;

        int index = hashFunction(key);
        category = new Category;
        category->key = key;
        category->next = table[index];
        table[index] = category;
        return category;
    }

    void enqueue(ParkingSpace* space) {
        Category* category = getCategory(makeKey(space->zone, space->vehicleType));
        QueueNode* node = new QueueNode{space, nullptr};

        if (category->rear)
            category->rear->next = node;
        else
            category->front = node;
        category->rear = node;
    }

    void dequeue(Category* category) {
        QueueNode* first = category->front;
        category->front = first->next;
        if (!category->front)
            category->rear = nullptr;
        delete first;
    }

    // The ID index and the list of all spaces use different links.
    int capacity = 1024;
    ParkingSpace** ids = new ParkingSpace*[capacity]{};

    int idBucket(const string& id) {
        unsigned int hash = 2166136261u;
        for (unsigned char c : id)
            hash = (hash ^ c) * 16777619u;
        return hash % capacity;
    }

    void indexSpace(ParkingSpace* space) {
        int bucket = idBucket(space->spaceID);
        space->nextID = ids[bucket];
        ids[bucket] = space;
    }

    void resizeIndex() {
        capacity *= 2;
        delete[] ids;
        ids = new ParkingSpace*[capacity]{};
        for (ParkingSpace* p = spacesHead; p; p = p->next)
            indexSpace(p);
    }

    void insert(const ParkingSpace& s) {
        if (totalSpaces == capacity)
            resizeIndex();
        recordSpace(s);
        ParkingSpace* space = new ParkingSpace(s);
        space->next = spacesHead;
        spacesHead = space;
        indexSpace(space);
        enqueue(space);
    }

    ParkingSpace* searchID(const string& id) {
        ParkingSpace* current = ids[idBucket(id)];
        while (current) {
            if (current->spaceID == id)
                return current;
            current = current->nextID;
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
        Category* category = findCategory(makeKey(zone, type));
        if (!category || !category->front)
            return false;

        result = category->front->space;
        return true;
    }

    bool findTicket(int ticket, ParkingSpace*& result) {
        ParkingSpace* current = spacesHead;
        while (current) {
            if (current->occupied && current->ticketID == ticket) {
                result = current;
                return true;
            }
            current = current->next;
        }
        return false;
    }

public:
    ParkSyncHashQueue() {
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

    ~ParkSyncHashQueue() {
        delete[] ids;
        for (int i = 0; i < TABLE_SIZE; i++) {
            while (table[i]) {
                Category* category = table[i];
                table[i] = category->next;
                while (category->front)
                    dequeue(category);
                delete category;
            }
        }

        while (spacesHead) {
            ParkingSpace* temp = spacesHead;
            spacesHead = spacesHead->next;
            delete temp;
        }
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

        dequeue(findCategory(makeKey(zone, type)));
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
        enqueue(result);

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
        ParkingSpace* current = spacesHead;
        while (current && shown < 20) {
            cout << current->spaceID << "\t"
                 << current->zone << "\t"
                 << current->vehicleType << "\t"
                 << (current->occupied ? "Occupied" : "Available") << endl;
            current = current->next;
            shown++;
        }

        cout << "Showing " << shown << " spaces.\n";
    }
};

int main() {
    ParkSyncHashQueue parking;
    int choice;

    do {
        cout << "\n===== PARKSYNC HASH TABLE + QUEUE FINAL =====\n";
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

