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
    ParkingSpace* nextFree = nullptr;
};

struct Node {
    ParkingSpace data;
    Node *left, *right;
    int height;

    Node(const ParkingSpace& s) {
        data = s;
        left = right = nullptr;
        height = 1;
    }
};

class ParkSyncAVL {
private:
    Node* root;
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


    int getHeight(Node* n) {
        return n ? n->height : 0;
    }

    int getBalance(Node* n) {
        return n ? getHeight(n->left) -
                   getHeight(n->right) : 0;
    }

    void updateHeight(Node* n) {
        n->height = 1 + max(getHeight(n->left),
                            getHeight(n->right));
    }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node* insert(Node* node, const ParkingSpace& s,
                 bool& added) {
        if (!node) {
            added = true;
            Node* fresh = new Node(s);
            recordSpace(s);
            enqueue(&fresh->data);
            return fresh;
        }

        if (s.spaceID < node->data.spaceID)
            node->left = insert(node->left, s, added);

        else if (s.spaceID > node->data.spaceID)
            node->right = insert(node->right, s, added);

        else
            return node;

        updateHeight(node);

        int b = getBalance(node);

        if (b > 1 &&
            s.spaceID < node->left->data.spaceID)
            return rotateRight(node);

        if (b < -1 &&
            s.spaceID > node->right->data.spaceID)
            return rotateLeft(node);

        if (b > 1 &&
            s.spaceID > node->left->data.spaceID) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (b < -1 &&
            s.spaceID < node->right->data.spaceID) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    Node* searchID(Node* node, const string& id) {
        if (!node || node->data.spaceID == id)
            return node;

        if (id < node->data.spaceID)
            return searchID(node->left, id);

        return searchID(node->right, id);
    }

    bool validZone(const string& zone) {
        return zone.size() == 1 && zone[0] >= 'A' && zone[0] <= 'E';
    }

    bool validType(string type) {
        return type == "Car" || type == "Bike" ||
               type == "Truck";
    }

    // Rotations reconnect nodes without moving the parking records.
    ParkingSpace* front[15]{};
    ParkingSpace* rear[15]{};

    void enqueue(ParkingSpace* space) {
        int index = group(space->zone, space->vehicleType);
        space->nextFree = nullptr;
        if (rear[index])
            rear[index]->nextFree = space;
        else
            front[index] = space;
        rear[index] = space;
    }

    void dequeue(ParkingSpace* space) {
        int index = group(space->zone, space->vehicleType);
        front[index] = space->nextFree;
        if (!front[index])
            rear[index] = nullptr;
        space->nextFree = nullptr;
    }

    bool findAvailable(const string& zone, const string& type,
                       ParkingSpace*& result) {
        result = front[group(zone, type)];
        return result != nullptr;
    }

    bool findTicket(Node* node, int ticket,
                    ParkingSpace*& result) {
        if (!node)
            return false;

        if (node->data.occupied &&
            node->data.ticketID == ticket) {
            result = &node->data;
            return true;
        }

        return findTicket(node->left, ticket, result) ||
               findTicket(node->right, ticket, result);
    }

    void countSpaces(Node* node, int& total,
                     int& available, int& occupied) {
        if (!node)
            return;

        total++;

        if (node->data.occupied)
            occupied++;
        else
            available++;

        countSpaces(node->left, total, available, occupied);
        countSpaces(node->right, total, available, occupied);
    }

    void display(Node* node, int& shown) {
        if (!node || shown >= 20)
            return;

        display(node->left, shown);

        if (shown < 20) {
            cout << node->data.spaceID << "\t"
                 << node->data.zone << "\t"
                 << node->data.vehicleType << "\t"
                 << (node->data.occupied ?
                     "Occupied" : "Available") << endl;
            shown++;
        }

        display(node->right, shown);
    }

    void destroy(Node* node) {
        if (!node)
            return;

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ParkSyncAVL() {
        root = nullptr;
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

            bool added = false;
            root = insert(root, s, added);
        }
    }

    ~ParkSyncAVL() {
        destroy(root);
    }

    void addParkingSpace() {
        ParkingSpace s;

        cout << "Enter parking space ID: ";
        cin >> s.spaceID;

        if (searchID(root, s.spaceID)) {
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

        bool added = false;
        root = insert(root, s, added);

        cout << "Parking space added successfully.\n";
    }

    // New V1.1 feature: Search by parking space ID
    void searchByID() {
        string id;

        cout << "Enter parking space ID: ";
        cin >> id;

        Node* result = searchID(root, id);

        if (!result) {
            cout << "Parking space not found.\n";
            return;
        }

        cout << "\nParking space found!\n";
        cout << "ID: " << result->data.spaceID << endl;
        cout << "Zone: " << result->data.zone << endl;
        cout << "Vehicle type: "
             << result->data.vehicleType << endl;
        cout << "Status: "
             << (result->data.occupied ?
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
        dequeue(result);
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

        if (!findTicket(root, ticket, result)) {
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

        if (!findTicket(root, ticket, result)) {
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
        display(root, shown);

        cout << "Showing " << shown << " spaces.\n";
    }
};

int main() {
    ParkSyncAVL parking;
    int choice;

    do {
        cout << "\n===== PARKSYNC AVL TREE FINAL =====\n";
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

