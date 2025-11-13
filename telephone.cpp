#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct Client {
    string name;
    string phone;
    bool isOccupied = false;
};

class HashTable {
    Client table[TABLE_SIZE];

    int hash1(string key) {
        int hash = 0;
        for (char c : key)
            hash = (hash + c) % TABLE_SIZE;
        return hash;
    }

    int hash2(string key) {
        int hash = 7;
        for (char c : key)
            hash = (hash * 31 + c) % TABLE_SIZE;
        return (hash % 7) + 1; // ensures non-zero value
    }

public:
    // Linear Probing
    void insertLinear(string name, string phone) {
        int index = hash1(name);
        int start = index;

        while (table[index].isOccupied) {
            index = (index + 1) % TABLE_SIZE;
            if (index == start) {
                cout << "Table is full!\n";
                return;
            }
        }
        table[index] = {name, phone, true};
    }

    // Quadratic Probing
    void insertQuadratic(string name, string phone) {
        int index = hash1(name);
        int i = 0;
        while (table[(index + i * i) % TABLE_SIZE].isOccupied && i < TABLE_SIZE) {
            i++;
        }
        int newIndex = (index + i * i) % TABLE_SIZE;
        table[newIndex] = {name, phone, true};
    }

    // Double Hashing
    void insertDoubleHash(string name, string phone) {
        int index = hash1(name);
        int step = hash2(name);
        int start = index;

        while (table[index].isOccupied) {
            index = (index + step) % TABLE_SIZE;
            if (index == start) {
                cout << "Table is full!\n";
                return;
            }
        }
        table[index] = {name, phone, true};
    }

    // Lookup Function
    void search(string name) {
        int index = hash1(name);
        int start = index;
        int step = hash2(name);

        // Try linear search
        for (int i = 0; i < TABLE_SIZE; i++) {
            int checkIndex = (index + i) % TABLE_SIZE;
            if (table[checkIndex].isOccupied && table[checkIndex].name == name) {
                cout << "Phone: " << table[checkIndex].phone << "\n";
                return;
            }
        }
        cout << "Client not found!\n";
    }

    // Display the table
    void display() {
        cout << "\n--- Telephone Directory (Hash Table) ---\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i].isOccupied)
                cout << i << " -> " << table[i].name << " : " << table[i].phone << "\n";
            else
                cout << i << " -> [Empty]\n";
        }
    }
};

int main() {
    HashTable ht;
    int choice;
    string name, phone;

    cout << "\n1. Linear Probing\n2. Quadratic Probing\n3. Double Hashing\n";
    cout << "Enter your choice: ";
    cin >> choice;

    int n;
    cout << "Enter number of clients: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "\nEnter client name: ";
        cin >> name;
        cout << "Enter phone number: ";
        cin >> phone;

        switch (choice) {
            case 1: ht.insertLinear(name, phone); break;
            case 2: ht.insertQuadratic(name, phone); break;
            case 3: ht.insertDoubleHash(name, phone); break;
            default: cout << "Invalid choice!"; return 0;
        }
    }

    ht.display();

    cout << "\nSearch client name: ";
    cin >> name;
    ht.search(name);

    return 0;
}
