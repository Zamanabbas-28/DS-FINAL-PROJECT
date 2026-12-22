#define NOMINMAX
#include <windows.h>
#include <psapi.h>
#include "Parking.h"
#include <chrono>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>
#include <limits>
using namespace std;
using Clock = chrono::steady_clock;

void report(const string& operation, Clock::time_point start, int repeats) {
    double us = chrono::duration<double, micro>(Clock::now() - start).count();
    cout << operation << "," << fixed << setprecision(5) << us / repeats << endl;
}

void check(bool passed) {
    if (!passed) {
        cerr << "Benchmark check failed." << endl;
        exit(1);
    }
}

bool readNumber(int& number) {
    string input;
    if (!(cin >> input))
        return false;

    istringstream stream(input);
    char extra;
    return (stream >> number) && !(stream >> extra);
}

bool validZone(const string& zone) {
    return zone.size() == 1 && zone[0] >= 'A' && zone[0] <= 'E';
}

bool validType(string type) {
    return type == "Car" || type == "Bike" || type == "Truck";
}

void Parking::assignSpace(ParkingSpace* result, const string& vehicle) {
    take(result);
    parked++;
    freeCount[group(result->zone, result->vehicleType)]--;
    result->occupied = true;
    result->vehicleNumber = vehicle;
    result->ticketID = nextTicketID++;
}

void Parking::releaseSpace(ParkingSpace* result) {
    parked--;
    freeCount[group(result->zone, result->vehicleType)]++;
    result->occupied = false;
    result->vehicleNumber = "";
    result->ticketID = 0;
    release(result);
}

bool Parking::loadDataset(int n) {
    ifstream file(n == 50000 ? "Dataset/parking.csv" : "Dataset/parking" + to_string(n) + ".csv");
    string line;
    if (!getline(file, line) || line != "spaceID,zone,vehicleType")
        return false;

    for (int i = 0; i < n; i++) {
        ParkingSpace s;
        if (!getline(file, line))
            return false;
        istringstream row(line);
        getline(row, s.spaceID, ',');
        getline(row, s.zone, ',');
        getline(row, s.vehicleType);
        if (!row || s.spaceID != "PS" + to_string(100001 + i) || !validZone(s.zone) ||
            !validType(s.vehicleType))
            return false;
        s.occupied = false;
        s.vehicleNumber = "";
        s.ticketID = 0;

        insert(s);
    }
    return !getline(file, line) && file.eof() && !file.bad();
}

void Parking::addParkingSpace() {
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

// Search by parking space ID
void Parking::searchByID() {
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
    cout << "Vehicle type: " << result->vehicleType << endl;
    cout << "Status: " << (result->occupied ? "Occupied" : "Available") << endl;
}

void Parking::searchAvailableSpace() {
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
        cout << "Available space: " << result->spaceID << endl;
    } else {
        cout << "No available space found.\n";
    }
}

void Parking::parkVehicle() {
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

    assignSpace(result, vehicle);

    cout << "Vehicle parked successfully!\n";
    cout << "Space ID: " << result->spaceID << endl;
    cout << "Ticket ID: " << result->ticketID << endl;
}

void Parking::searchByTicket() {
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

void Parking::exitVehicle() {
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

    releaseSpace(result);

    cout << "Vehicle exit completed.\n";
}

void Parking::displayByZone() {
    cout << "Zone\tCar\tBike\tTruck\n";
    for (int i = 0; i < 5; i++) {
        cout << char('A' + i);
        for (int j = 0; j < 3; j++)
            cout << "\t" << freeCount[3 * i + j];
        cout << endl;
    }
}

void Parking::displaySummary() {
    int total = totalSpaces;
    int occupied = parked;
    int available = total - occupied;

    cout << "\n----- PARKING SUMMARY -----\n";
    cout << "Total spaces: " << total << endl;
    cout << "Available: " << available << endl;
    cout << "Occupied: " << occupied << endl;
}

// Run on a fresh dataset. Only the operations inside each loop are timed.
void Parking::benchmark() {
    string zone = "A", type = "Car", vehicle = "ABC123";
    ParkingSpace* space = nullptr;
    string ids[] = {"PS100001", "PS125000", "PS150000", "PS999999"};

    for (const string& id : ids) {
        int found = 0;
        auto start = Clock::now();
        for (int i = 0; i < 100; i++) {
            auto item = searchID(id);
            if (item && item->spaceID == id)
                found++;
        }
        report(id, start, 100);
        check(found == (id == "PS999999" ? 0 : 100));
    }

    auto start = Clock::now();
    for (int i = 0; i < 100; i++) {
        check(findAvailable(zone, type, space));
        assignSpace(space, vehicle);
    }
    report("Park", start, 100);

    // Leave just the last A Car space free.
    while (parked < 3333) {
        check(findAvailable(zone, type, space));
        assignSpace(space, vehicle);
    }
    start = Clock::now();
    for (int i = 0; i < 100; i++)
        check(findAvailable(zone, type, space) && space->spaceID == "PS149996");
    report("One left", start, 100);
    assignSpace(space, vehicle);

    start = Clock::now();
    for (int i = 0; i < 100; i++)
        check(!findAvailable(zone, type, space));
    report("Full", start, 100);
    check(parked == 3334 && freeCount[0] == 0);

    start = Clock::now();
    for (int i = 0; i < 100; i++)
        check(countOccupied() == parked);
    report("Count occupied", start, 100);

    // Sample tickets across the full category instead of only recent arrivals.
    start = Clock::now();
    for (int i = 0; i < 100; i++) {
        int ticket = 1001 + i * 33;
        check(findTicket(ticket, space) && space->vehicleNumber == vehicle);
        releaseSpace(space);
    }
    report("Exit", start, 100);
    check(parked == 3234 && freeCount[0] == 100);

    start = Clock::now();
    for (int i = 0; i < 100; i++) {
        ParkingSpace s{};
        s.spaceID = "PS" + to_string(150001 + i);
        s.zone = "B";
        s.vehicleType = "Bike";
        check(!searchID(s.spaceID));
        insert(s);
    }
    report("Add", start, 100);
    check(totalSpaces == 50100);
}

void Parking::menu() {
    int choice;

    do {
        cout << "\n===== PARKSYNC =====\n";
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
        case 1:
            addParkingSpace();
            break;
        case 2:
            searchAvailableSpace();
            break;
        case 3:
            parkVehicle();
            break;
        case 4:
            exitVehicle();
            break;
        case 5:
            displaySummary();
            break;
        case 6:
            displayAllSpaces();
            break;
        case 7:
            searchByID();
            break;
        case 8:
            searchByTicket();
            break;
        case 9:
            displayByZone();
            break;
        case 0:
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// Each group uses the same six requests on every implementation.
void Parking::stress() {
    string types[] = {"Car", "Bike", "Truck"};
    string vehicle = "ABC123";
    string missing = "PS999999";
    ParkingSpace* space = nullptr;
    for (int i = 0; i < 2000; i++) {
        string zone(1, char('A' + i % 5));
        string type = types[i % 3];
        string id = "PS" + to_string(100001 + (i * 7919) % totalSpaces);
        check(searchID(id) != nullptr);
        check(searchID(missing) == nullptr);
        check(findAvailable(zone, type, space));
        check(!space->occupied && space->zone == zone && space->vehicleType == type);
        check(findAvailable(zone, type, space));
        assignSpace(space, vehicle);
        int ticket = space->ticketID;
        ParkingSpace* found = nullptr;
        check(findTicket(ticket, found) && found == space);
        check(findTicket(ticket, found) && found == space);
        releaseSpace(found);
    }
    check(parked == 0);
}

int stressRun(int choice, int n, ostream& log) {
    const char* names[] = {"Array", "AVL", "HashQueue"};
    auto start = Clock::now();
    auto parking = choice == 1 ? createArray() : choice == 2 ? createAVL() : createHashQueue();
    if (!parking->loadDataset(n)) {
        cerr << "Check the generated CSV files.\n";
        return 1;
    }
    auto loaded = Clock::now();
    parking->stress();
    auto end = Clock::now();
    PROCESS_MEMORY_COUNTERS memory{};
    if (!GetProcessMemoryInfo(GetCurrentProcess(), &memory, sizeof(memory)))
        return 1;
    double loadMs = chrono::duration<double, milli>(loaded - start).count();
    double workMs = chrono::duration<double, milli>(end - loaded).count();
    log << names[choice - 1] << ',' << n << ",12000," << fixed << setprecision(3)
        << loadMs << ',' << workMs << ',' << memory.PeakWorkingSetSize / 1000000.0 << endl;
    return log ? 0 : 1;
}

int run(int choice, bool timing) {
    auto start = Clock::now();
    unique_ptr<Parking> parking;
    if (choice == 1)
        parking = createArray();
    else if (choice == 2)
        parking = createAVL();
    else
        parking = createHashQueue();

    if (!parking->loadDataset()) {
        cerr << "Cannot load Dataset/parking.csv. Check the file and working directory.\n";
        return 1;
    }
    if (timing) {
        report("Load", start, 1);
        parking->benchmark();
    } else {
        parking->menu();
    }
    return 0;
}

int main(int argc, char* argv[]) {
    string names[] = {"Array", "AVL", "HashQueue"};
    if (argc == 4 && string(argv[1]) == "--stress") {
        for (int choice = 1; choice <= 3; choice++)
            for (int n : {10000, 25000, 50000, 100000})
                if (argv[2] == to_string(choice) && argv[3] == to_string(n))
                    return stressRun(choice, n, cout);
        return 1;
    }
    if (argc > 1) {
        if (string(argv[1]) == "--benchmark" && argc == 3) {
            for (int i = 0; i < 3; i++)
                if (names[i] == argv[2])
                    return run(i + 1, true);
        }
        cerr << "Usage: ParkSync --benchmark Array|AVL|HashQueue\n";
        return 1;
    }
    while (true) {
        cout << "\n===== PARKSYNC =====\n1. Unsorted array\n2. AVL tree\n"
             << "3. Hash table and queue\n4. Benchmark all (microseconds per operation)\n5. Export stress test to benchmarks/Session.csv\n0. "
                "Quit\nChoice: ";
        int choice;
        if (!readNumber(choice)) {
            if (!cin)
                return 0;
            cout << "Invalid number.\n";
            continue;
        }
        if (choice == 0)
            return 0;
        if (choice >= 1 && choice <= 3)
            return run(choice, false);
        if (choice == 5) {
            ofstream log("benchmarks/Session.csv");
            log << "Structure,N,Operations,Load_ms,Mixed_ms,Peak_MB\n";
            for (int n : {10000, 25000, 50000, 100000}) {
                for (int i = 1; i <= 3; i++) {
                    if (stressRun(i, n, log)) return 1;
                    cout << names[i - 1] << " completed " << n << " spaces\n";
                }
            }
            cout << "Session.csv uses the running peak of this process.\n";
            continue;
        }
        if (choice == 4) {
            for (int i = 1; i <= 3; i++) {
                cout << names[i - 1] << endl;
                if (run(i, true))
                    return 1;
            }
        } else
            cout << "Invalid choice.\n";
    }
}


