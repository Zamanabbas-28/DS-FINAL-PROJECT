#include "Dataset/Parking.h"
#include <algorithm>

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

class ParkSyncAVL : public Parking {
private:
    Node* root;

    int getHeight(Node* n) {
        return n ? n->height : 0;
    }

    int getBalance(Node* n) {
        return n ? getHeight(n->left) - getHeight(n->right) : 0;
    }

    void updateHeight(Node* n) {
        n->height = 1 + max(getHeight(n->left), getHeight(n->right));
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

    Node* insert(Node* node, const ParkingSpace& s, bool& added) {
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

        if (b > 1 && s.spaceID < node->left->data.spaceID)
            return rotateRight(node);

        if (b < -1 && s.spaceID > node->right->data.spaceID)
            return rotateLeft(node);

        if (b > 1 && s.spaceID > node->left->data.spaceID) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (b < -1 && s.spaceID < node->right->data.spaceID) {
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

    bool findAvailable(const string& zone, const string& type, ParkingSpace*& result) override {
        result = front[group(zone, type)];
        return result != nullptr;
    }

    bool findTicket(Node* node, int ticket, ParkingSpace*& result) {
        if (!node)
            return false;

        if (node->data.occupied && node->data.ticketID == ticket) {
            result = &node->data;
            return true;
        }

        return findTicket(node->left, ticket, result) || findTicket(node->right, ticket, result);
    }

    void display(Node* node, int& shown) {
        if (!node || shown >= 20)
            return;

        display(node->left, shown);

        if (shown < 20) {
            cout << node->data.spaceID << "\t" << node->data.zone << "\t" << node->data.vehicleType
                 << "\t" << (node->data.occupied ? "Occupied" : "Available") << endl;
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
    }

    ~ParkSyncAVL() {
        destroy(root);
    }

    int countOccupied(Node* node) {
        if (!node)
            return 0;
        return int(node->data.occupied) + countOccupied(node->left) + countOccupied(node->right);
    }

    int countOccupied() override {
        return countOccupied(root);
    }

    void displayAllSpaces() override {
        int shown = 0;

        cout << "\nID\t\tZone\tType\tStatus\n";
        display(root, shown);

        cout << "Showing " << shown << " spaces.\n";
    }

    void insert(const ParkingSpace& s) override {
        bool added = false;
        root = insert(root, s, added);
    }

    ParkingSpace* searchID(const string& id) override {
        Node* node = searchID(root, id);
        return node ? &node->data : nullptr;
    }

    bool findTicket(int ticket, ParkingSpace*& result) override {
        return findTicket(root, ticket, result);
    }

    void take(ParkingSpace* space) override {
        dequeue(space);
    }

    void release(ParkingSpace* space) override {
        enqueue(space);
    }
};

unique_ptr<Parking> createAVL() {
    return make_unique<ParkSyncAVL>();
}
