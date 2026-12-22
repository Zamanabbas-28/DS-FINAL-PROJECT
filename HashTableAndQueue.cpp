#include "Dataset/Parking.h"
#include <algorithm>

struct QueueNode {
    ParkingSpace* space;
    QueueNode* next;
};

struct Category {
    string key;
    QueueNode *front = nullptr, *rear = nullptr;
    Category* next = nullptr;
};

class ParkSyncHashQueue : public Parking {
private:
    static const int TABLE_SIZE = 101;
    Category* table[TABLE_SIZE]{};
    ParkingSpace* spacesHead = nullptr;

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
    ParkingSpace** ids = new ParkingSpace* [capacity] {};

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
        ids = new ParkingSpace* [capacity] {};
        for (ParkingSpace* p = spacesHead; p; p = p->next)
            indexSpace(p);
    }

    void insert(const ParkingSpace& s) override {
        if (totalSpaces == capacity)
            resizeIndex();
        recordSpace(s);
        ParkingSpace* space = new ParkingSpace(s);
        space->next = spacesHead;
        spacesHead = space;
        indexSpace(space);
        enqueue(space);
    }

    ParkingSpace* searchID(const string& id) override {
        ParkingSpace* current = ids[idBucket(id)];
        while (current) {
            if (current->spaceID == id)
                return current;
            current = current->nextID;
        }
        return nullptr;
    }

    bool findAvailable(const string& zone, const string& type, ParkingSpace*& result) override {
        Category* category = findCategory(makeKey(zone, type));
        if (!category || !category->front)
            return false;

        result = category->front->space;
        return true;
    }

    bool findTicket(int ticket, ParkingSpace*& result) override {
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

    int countOccupied() override {
        int count = 0;
        for (ParkingSpace* p = spacesHead; p; p = p->next)
            if (p->occupied)
                count++;
        return count;
    }

    void displayAllSpaces() override {
        int shown = 0;

        cout << "\nID\t\tZone\tType\tStatus\n";
        ParkingSpace* current = spacesHead;
        while (current && shown < 20) {
            cout << current->spaceID << "\t" << current->zone << "\t" << current->vehicleType
                 << "\t" << (current->occupied ? "Occupied" : "Available") << endl;
            current = current->next;
            shown++;
        }

        cout << "Showing " << shown << " spaces.\n";
    }

    void take(ParkingSpace* space) override {
        dequeue(findCategory(makeKey(space->zone, space->vehicleType)));
    }

    void release(ParkingSpace* space) override {
        enqueue(space);
    }
};

unique_ptr<Parking> createHashQueue() {
    return make_unique<ParkSyncHashQueue>();
}
