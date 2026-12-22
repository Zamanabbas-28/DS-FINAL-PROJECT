#pragma once
#include <iostream>
#include <memory>
#include <string>
using namespace std;

struct ParkingSpace {
    string spaceID, zone, vehicleType, vehicleNumber;
    bool occupied = false;
    int ticketID = 0;
    long long freeOrder = 0;
    ParkingSpace* nextFree = nullptr;
    ParkingSpace* next = nullptr;
    ParkingSpace* nextID = nullptr;
};

class Parking {
protected:
    int nextTicketID = 1001;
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

    virtual void insert(const ParkingSpace& s) = 0;
    virtual ParkingSpace* searchID(const string& id) = 0;
    virtual bool findAvailable(const string& zone, const string& type, ParkingSpace*& result) = 0;
    virtual bool findTicket(int ticket, ParkingSpace*& result) = 0;
    virtual void take(ParkingSpace* space) = 0;
    virtual void release(ParkingSpace* space) = 0;
    virtual int countOccupied() = 0;
    virtual void displayAllSpaces() = 0;

    void assignSpace(ParkingSpace* result, const string& vehicle);
    void releaseSpace(ParkingSpace* result);
    void addParkingSpace();
    void searchByID();
    void searchAvailableSpace();
    void parkVehicle();
    void searchByTicket();
    void exitVehicle();
    void displayByZone();
    void displaySummary();

public:
    virtual ~Parking() = default;
    bool loadDataset(int n = 50000);
    void stress();
    void menu();
    void benchmark();
};

unique_ptr<Parking> createArray();
unique_ptr<Parking> createAVL();
unique_ptr<Parking> createHashQueue();

