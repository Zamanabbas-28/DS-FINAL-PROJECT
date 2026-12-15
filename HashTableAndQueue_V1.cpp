#include <iostream>
#include <string>
using namespace std;

struct ParkingSpace {
    string spaceID, zone, vehicleType;
    bool occupied;
    string vehicleNumber;
    int ticketID;
    ParkingSpace* next;
};

struct QueueNode {
    ParkingSpace* space;
    QueueNode* next;

    explicit QueueNode(ParkingSpace* s) : space(s), next(nullptr) {}
};

struct Category {
    string key;
    QueueNode *front, *rear;
    Category* next;

    explicit Category(const string& k)
        : key(k), front(nullptr), rear(nullptr), next(nullptr) {}
};

class ParkSyncHashQueue {
private:
    static const int TABLE_SIZE = 101;
    Category* table[TABLE_SIZE];
    ParkingSpace* spacesHead;
    int nextTicketID;
    int totalSpaces;

    string makeKey(const string& zone, const string& type) const {
        return zone + "|" + type;
    }

    int hashFunction(const string& key) const {
        unsigned long hash = 0;
        for (unsigned char c : key)
            hash = (hash * 31 + c) % TABLE_SIZE;
        return static_cast<int>(hash);
    }

    Category* findCategory(const string& key) const {
        int index = hashFunction(key);
        Category* current = table[index];

        while (current) {
            if (current->key == key) return current;
            current = current->next;
        }
        return nullptr;
    }

    Category* getCategory(const string& key) {
        Category* category = findCategory(key);
        if (category) return category;

        int index = hashFunction(key);
        category = new Category(key);
        category->next = table[index];
        table[index] = category;
        return category;
    }

    void enqueue(Category* category, ParkingSpace* space) {
        QueueNode* node = new QueueNode(space);

        if (!category->rear) {
            category->front = category->rear = node;
        } else {
            category->rear->next = node;
            category->rear = node;
        }
    }

    ParkingSpace* dequeue(Category* category) {
        if (!category || !category->front) return nullptr;

        QueueNode* temp = category->front;
        ParkingSpace* result = temp->space;
        category->front = category->front->next;

        if (!category->front) category->rear = nullptr;

        delete temp;
        return result;
    }

    bool idExists(const string& id) const {
        ParkingSpace* current = spacesHead;
        while (current) {
            if (current->spaceID == id) return true;
            current = current->next;
        }
        return false;
    }

    ParkingSpace* findTicket(int ticket) const {
        ParkingSpace* current = spacesHead;
        while (current) {
            if (current->occupied && current->ticketID == ticket)
                return current;
            current = current->next;
        }
        return nullptr;
    }

public:
    ParkSyncHashQueue()
        : spacesHead(nullptr), nextTicketID(1001), totalSpaces(0) {
        for (int i = 0; i < TABLE_SIZE; ++i)
            table[i] = nullptr;

        const string zones[] = {"A", "B", "C", "D", "E"};
        const string types[] = {"Car", "Bike", "Truck"};

        // Create 50,000 sample parking spaces.
        for (int i = 0; i < 50000; ++i) {
            ParkingSpace* s = new ParkingSpace;
            s->spaceID = "PS" + to_string(100001 + i);
            s->zone = zones[i % 5];
            s->vehicleType = types[i % 3];
            s->occupied = false;
            s->vehicleNumber = "";
            s->ticketID = 0;

            s->next = spacesHead;
            spacesHead = s;

            enqueue(getCategory(makeKey(s->zone, s->vehicleType)), s);
            ++totalSpaces;
        }
    }

    ~ParkSyncHashQueue() {
        // Queue nodes and category nodes do not own ParkingSpace records.
        for (int i = 0; i < TABLE_SIZE; ++i) {
            Category* category = table[i];

            while (category) {
                Category* nextCategory = category->next;
                QueueNode* q = category->front;

                while (q) {
                    QueueNode* nextQ = q->next;
                    delete q;
                    q = nextQ;
                }

                delete category;
                category = nextCategory;
            }
        }

        ParkingSpace* current = spacesHead;
        while (current) {
            ParkingSpace* nextSpace = current->next;
            delete current;
            current = nextSpace;
        }
    }

    ParkSyncHashQueue(const ParkSyncHashQueue&) = delete;
    ParkSyncHashQueue& operator=(const ParkSyncHashQueue&) = delete;

    void addParkingSpace() {
        string id, zone, type;

        cout << "Enter parking space ID: ";
        cin >> id;

        if (idExists(id)) {
            cout << "ID already exists.\n";
            return;
        }

        cout << "Enter zone: ";
        cin >> zone;
        cout << "Enter vehicle type (Car/Bike/Truck): ";
        cin >> type;

        ParkingSpace* s = new ParkingSpace;
        s->spaceID = id;
        s->zone = zone;
        s->vehicleType = type;
        s->occupied = false;
        s->vehicleNumber = "";
        s->ticketID = 0;

        s->next = spacesHead;
        spacesHead = s;

        enqueue(getCategory(makeKey(zone, type)), s);
        ++totalSpaces;

        cout << "Parking space added successfully.\n";
    }

    void searchAvailableSpace() {
        string zone, type;

        cout << "Enter zone: ";
        cin >> zone;
        cout << "Enter vehicle type (Car/Bike/Truck): ";
        cin >> type;

        Category* category = findCategory(makeKey(zone, type));

        if (!category || !category->front) {
            cout << "No available space found.\n";
            return;
        }

        ParkingSpace* s = category->front->space;
        cout << "Available space: " << s->spaceID
             << " | Zone: " << s->zone
             << " | Type: " << s->vehicleType << '\n';
    }

    void parkVehicle() {
        string zone, type, vehicle;

        cout << "Enter parking zone: ";
        cin >> zone;
        cout << "Enter vehicle type (Car/Bike/Truck): ";
        cin >> type;
        cout << "Enter vehicle registration: ";
        cin >> vehicle;

        Category* category = findCategory(makeKey(zone, type));

        if (!category || !category->front) {
            cout << "No suitable parking space available.\n";
            return;
        }

        ParkingSpace* s = dequeue(category);
        s->occupied = true;
        s->vehicleNumber = vehicle;
        s->ticketID = nextTicketID++;

        cout << "Vehicle parked successfully.\n"
             << "Space ID: " << s->spaceID << '\n'
             << "Ticket ID: " << s->ticketID << '\n';
    }

    void exitVehicle() {
        int ticket;
        cout << "Enter ticket ID: ";
        cin >> ticket;

        ParkingSpace* s = findTicket(ticket);

        if (!s) {
            cout << "Ticket not found or session is not active.\n";
            return;
        }

        cout << "Vehicle: " << s->vehicleNumber
             << " | Space ID: " << s->spaceID << '\n';

        s->occupied = false;
        s->vehicleNumber.clear();
        s->ticketID = 0;

        enqueue(getCategory(makeKey(s->zone, s->vehicleType)), s);
        cout << "Vehicle exit completed. Space is available again.\n";
    }

    void displaySummary() const {
        int available = 0, occupied = 0;
        ParkingSpace* current = spacesHead;

        while (current) {
            if (current->occupied) ++occupied;
            else ++available;
            current = current->next;
        }

        cout << "\n----- PARKING SUMMARY -----\n"
             << "Total spaces: " << totalSpaces << '\n'
             << "Available: " << available << '\n'
             << "Occupied: " << occupied << '\n';
    }

    void displayAllSpaces() const {
        ParkingSpace* current = spacesHead;
        int count = 0;

        cout << "\nID\t\tZone\tType\tStatus\n";

        while (current && count < 20) {
            cout << current->spaceID << "\t"
                 << current->zone << "\t"
                 << current->vehicleType << "\t"
                 << (current->occupied ? "Occupied" : "Available") << '\n';

            current = current->next;
            ++count;
        }

        cout << "Showing up to 20 spaces.\n";
    }
};

int main() {
    ParkSyncHashQueue parking;
    int choice;

    do {
        cout << "\n===== PARKSYNC HASH TABLE + QUEUE V1 =====\n"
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
