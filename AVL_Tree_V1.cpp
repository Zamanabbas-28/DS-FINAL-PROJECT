#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct ParkingSpace {
    string spaceID, zone, vehicleType;
    bool occupied;
    string vehicleNumber;
    int ticketID;
};

struct Node {
    ParkingSpace data;
    Node *left, *right;
    int height;

    Node(ParkingSpace s) : data(s), left(nullptr), right(nullptr), height(1) {}
};

class ParkSyncAVL {
private:
    Node* root;
    int nextTicketID;

    int height(Node* n) const {
        return n ? n->height : 0;
    }

    int balance(Node* n) const {
        return n ? height(n->left) - height(n->right) : 0;
    }

    void update(Node* n) {
        n->height = 1 + max(height(n->left), height(n->right));
    }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* t = x->right;
        x->right = y;
        y->left = t;
        update(y);
        update(x);
        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* t = y->left;
        y->left = x;
        x->right = t;
        update(x);
        update(y);
        return y;
    }

    Node* insert(Node* n, const ParkingSpace& s, bool& added) {
        if (!n) {
            added = true;
            return new Node(s);
        }

        if (s.spaceID < n->data.spaceID)
            n->left = insert(n->left, s, added);
        else if (s.spaceID > n->data.spaceID)
            n->right = insert(n->right, s, added);
        else
            return n;

        update(n);
        int b = balance(n);

        if (b > 1 && s.spaceID < n->left->data.spaceID)
            return rotateRight(n);
        if (b < -1 && s.spaceID > n->right->data.spaceID)
            return rotateLeft(n);
        if (b > 1 && s.spaceID > n->left->data.spaceID) {
            n->left = rotateLeft(n->left);
            return rotateRight(n);
        }
        if (b < -1 && s.spaceID < n->right->data.spaceID) {
            n->right = rotateRight(n->right);
            return rotateLeft(n);
        }
        return n;
    }

    Node* searchID(Node* n, const string& id) const {
        if (!n || n->data.spaceID == id) return n;
        if (id < n->data.spaceID) return searchID(n->left, id);
        return searchID(n->right, id);
    }

    bool findAvailable(Node* n, const string& zone, const string& type,
                       ParkingSpace*& result) {
        if (!n) return false;
        if (findAvailable(n->left, zone, type, result)) return true;

        if (n->data.zone == zone && n->data.vehicleType == type &&
            !n->data.occupied) {
            result = &n->data;
            return true;
        }
        return findAvailable(n->right, zone, type, result);
    }

    bool findTicket(Node* n, int ticket, ParkingSpace*& result) {
        if (!n) return false;
        if (n->data.occupied && n->data.ticketID == ticket) {
            result = &n->data;
            return true;
        }
        return findTicket(n->left, ticket, result) ||
               findTicket(n->right, ticket, result);
    }

    void summary(Node* n, int& total, int& available, int& occupied) const {
        if (!n) return;
        ++total;
        if (n->data.occupied) ++occupied;
        else ++available;
        summary(n->left, total, available, occupied);
        summary(n->right, total, available, occupied);
    }

    void display(Node* n, int& count) const {
        if (!n || count >= 20) return;
        display(n->left, count);
        if (count < 20) {
            cout << n->data.spaceID << "\t"
                 << n->data.zone << "\t"
                 << n->data.vehicleType << "\t"
                 << (n->data.occupied ? "Occupied" : "Available") << '\n';
            ++count;
        }
        display(n->right, count);
    }

    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    ParkSyncAVL() : root(nullptr), nextTicketID(1001) {
        const string zones[] = {"A", "B", "C", "D", "E"};
        const string types[] = {"Car", "Bike", "Truck"};

        for (int i = 0; i < 50000; ++i) {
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

    ParkSyncAVL(const ParkSyncAVL&) = delete;
    ParkSyncAVL& operator=(const ParkSyncAVL&) = delete;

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
        cout << "Enter vehicle type (Car/Bike/Truck): ";
        cin >> s.vehicleType;

        s.occupied = false;
        s.vehicleNumber = "";
        s.ticketID = 0;

        bool added = false;
        root = insert(root, s, added);
        cout << (added ? "Parking space added successfully.\n"
                       : "Could not add parking space.\n");
    }

    void searchAvailableSpace() {
        string zone, type;
        ParkingSpace* result = nullptr;

        cout << "Enter zone: ";
        cin >> zone;
        cout << "Enter vehicle type (Car/Bike/Truck): ";
        cin >> type;

        if (findAvailable(root, zone, type, result)) {
            cout << "Available space: " << result->spaceID
                 << " | Zone: " << result->zone
                 << " | Type: " << result->vehicleType << '\n';
        } else {
            cout << "No available space found.\n";
        }
    }

    void parkVehicle() {
        string zone, type, vehicle;
        ParkingSpace* result = nullptr;

        cout << "Enter zone: ";
        cin >> zone;
        cout << "Enter vehicle type (Car/Bike/Truck): ";
        cin >> type;
        cout << "Enter vehicle registration: ";
        cin >> vehicle;

        if (!findAvailable(root, zone, type, result)) {
            cout << "No suitable parking space available.\n";
            return;
        }

        result->occupied = true;
        result->vehicleNumber = vehicle;
        result->ticketID = nextTicketID++;

        cout << "Vehicle parked successfully.\n"
             << "Space ID: " << result->spaceID << '\n'
             << "Ticket ID: " << result->ticketID << '\n';
    }

    void exitVehicle() {
        int ticket;
        ParkingSpace* result = nullptr;

        cout << "Enter ticket ID: ";
        cin >> ticket;

        if (!findTicket(root, ticket, result)) {
            cout << "Ticket not found or session is not active.\n";
            return;
        }

        cout << "Vehicle: " << result->vehicleNumber
             << " | Space: " << result->spaceID << '\n';

        result->occupied = false;
        result->vehicleNumber.clear();
        result->ticketID = 0;
        cout << "Vehicle exit completed. Space is available again.\n";
    }

    void displaySummary() const {
        int total = 0, available = 0, occupied = 0;
        summary(root, total, available, occupied);

        cout << "\n----- PARKING SUMMARY -----\n"
             << "Total spaces: " << total << '\n'
             << "Available: " << available << '\n'
             << "Occupied: " << occupied << '\n';
    }

    void displayAllSpaces() const {
        int count = 0;
        cout << "\nID\t\tZone\tType\tStatus\n";
        display(root, count);
        cout << "Showing up to 20 spaces.\n";
    }
};

int main() {
    ParkSyncAVL parking;
    int choice;

    do {
        cout << "\n===== PARKSYNC AVL TREE V1 =====\n"
             << "1. Add parking space\n"
             << "2. Search available space\n"
             << "3. Park vehicle\n"
             << "4. Vehicle exit\n"
             << "5. Parking summary\n"
             << "6. Display parking spaces\n"
             << "0. Exit\n"
             << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Exiting.\n";
            break;
        }

        switch (choice) {
            case 1: parking.addParkingSpace(); break;
            case 2: parking.searchAvailableSpace(); break;
            case 3: parking.parkVehicle(); break;
            case 4: parking.exitVehicle(); break;
            case 5: parking.displaySummary(); break;
            case 6: parking.displayAllSpaces(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
