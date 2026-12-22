#include "Dataset/Parking.h"
#include <algorithm>

class UnsortedParkingArray : public Parking {
private:
    ParkingSpace* spaces;
    int size, capacity;
    long long sequence = 0;

    void increaseCapacity() {
        int newCapacity = capacity * 2;
        ParkingSpace* temp = new ParkingSpace[newCapacity];

        for (int i = 0; i < size; i++)
            temp[i] = spaces[i];

        delete[] spaces;
        spaces = temp;
        capacity = newCapacity;
    }

    void insert(const ParkingSpace& s) override {
        if (size == capacity)
            increaseCapacity();

        recordSpace(s);
        spaces[size] = s;
        spaces[size].freeOrder = ++sequence;
        size++;
    }

    ParkingSpace* searchID(const string& id) override {
        for (int i = 0; i < size; i++) {
            if (spaces[i].spaceID == id)
                return &spaces[i];
        }
        return nullptr;
    }

    bool findAvailable(const string& zone, const string& type, ParkingSpace*& result) override {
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

    bool findTicket(int ticket, ParkingSpace*& result) override {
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
    }

    ~UnsortedParkingArray() {
        delete[] spaces;
    }

    int countOccupied() override {
        int count = 0;
        for (int i = 0; i < size; i++)
            if (spaces[i].occupied)
                count++;
        return count;
    }

    void displayAllSpaces() override {
        int shown = 0;

        cout << "\nID\t\tZone\tType\tStatus\n";
        for (int i = 0; i < size && i < 20; i++) {
            cout << spaces[i].spaceID << "\t" << spaces[i].zone << "\t" << spaces[i].vehicleType
                 << "\t" << (spaces[i].occupied ? "Occupied" : "Available") << endl;
            shown++;
        }

        cout << "Showing " << shown << " spaces.\n";
    }

    void take(ParkingSpace*) override {
        // The array checks the occupied flag directly.
    }

    void release(ParkingSpace* space) override {
        space->freeOrder = ++sequence;
    }
};

unique_ptr<Parking> createArray() {
    return make_unique<UnsortedParkingArray>();
}
