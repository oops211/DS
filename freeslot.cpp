#include <iostream>
#include <string>
using namespace std;

struct Node {
    int startTime;      // appointment start time in hours (24-hour format)
    int endTime;        // appointment end time
    bool booked;        // true = booked, false = free
    string name;        // booked person name
    Node* next;
    Node* prev;
};

class Appointment {
    Node* head;

public:
    Appointment() {
        head = NULL;
        createSlots();
    }

    // Create appointment slots (9 AM - 5 PM)
    void createSlots() {
        for (int i = 9; i < 17; i++) {
            Node* newNode = new Node;
            newNode->startTime = i;
            newNode->endTime = i + 1;
            newNode->booked = false;
            newNode->name = "";
            newNode->next = NULL;
            newNode->prev = NULL;

            if (head == NULL) {
                head = newNode;
            } else {
                Node* temp = head;
                while (temp->next != NULL)
                    temp = temp->next;
                temp->next = newNode;
                newNode->prev = temp;
            }
        }
    }

    // Display all slots
    void displaySlots() {
        Node* temp = head;
        cout << "\n----------------------------------\n";
        cout << "   Time Slot        Status\n";
        cout << "----------------------------------\n";
        while (temp != NULL) {
            cout << temp->startTime << ":00 - " << temp->endTime << ":00\t";
            if (temp->booked)
                cout << "Booked by " << temp->name << endl;
            else
                cout << "Available\n";
            temp = temp->next;
        }
        cout << "----------------------------------\n";
    }

    // Book appointment
    void bookAppointment() {
        int st;
        cout << "Enter start time (9-16): ";
        cin >> st;

        Node* temp = head;
        while (temp != NULL) {
            if (temp->startTime == st) {
                if (temp->booked)
                    cout << "Slot already booked!\n";
                else {
                    cout << "Enter your name: ";
                    cin >> temp->name;
                    temp->booked = true;
                    cout << "Appointment booked successfully!\n";
                }
                return;
            }
            temp = temp->next;
        }
        cout << "Invalid time! Please enter between 9 to 16.\n";
    }

    // Cancel appointment
    void cancelAppointment() {
        int st;
        cout << "Enter start time (9-16): ";
        cin >> st;

        Node* temp = head;
        while (temp != NULL) {
            if (temp->startTime == st) {
                if (!temp->booked)
                    cout << "This slot is not booked!\n";
                else {
                    temp->booked = false;
                    temp->name = "";
                    cout << "Appointment cancelled successfully!\n";
                }
                return;
            }
            temp = temp->next;
        }
        cout << "Invalid time! Please enter between 9 to 16.\n";
    }

    // Sort by swapping data (simple bubble sort)
    void sortByData() {
        if (head == NULL) return;
        Node* i;
        Node* j;

        for (i = head; i->next != NULL; i = i->next) {
            for (j = i->next; j != NULL; j = j->next) {
                if (i->startTime > j->startTime) {
                    swap(i->startTime, j->startTime);
                    swap(i->endTime, j->endTime);
                    swap(i->booked, j->booked);
                    swap(i->name, j->name);
                }
            }
        }
        cout << "List sorted by swapping data!\n";
    }

    // Sort by manipulating pointers
    void sortByPointers() {
        if (!head) return;

        bool swapped;
        Node* last = NULL;
        do {
            swapped = false;
            Node* curr = head;
            while (curr->next != last) {
                if (curr->startTime > curr->next->startTime) {
                    // Swap nodes instead of data
                    Node* nxt = curr->next;
                    Node* prev = curr->prev;

                    curr->next = nxt->next;
                    nxt->prev = prev;

                    if (nxt->next)
                        nxt->next->prev = curr;
                    nxt->next = curr;
                    curr->prev = nxt;

                    if (prev)
                        prev->next = nxt;
                    else
                        head = nxt;

                    swapped = true;
                } else {
                    curr = curr->next;
                }
            }
            last = curr;
        } while (swapped);

        cout << "List sorted using pointer manipulation!\n";
    }
};

int main() {
    Appointment app;
    int choice;

    while (true) {
        cout << "\n======= Appointment Booking System =======";
        cout << "\n1. Display Available Slots";
        cout << "\n2. Book Appointment";
        cout << "\n3. Cancel Appointment";
        cout << "\n4. Sort by Data";
        cout << "\n5. Sort by Pointer Manipulation";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: app.displaySlots(); break;
            case 2: app.bookAppointment(); break;
            case 3: app.cancelAppointment(); break;
            case 4: app.sortByData(); break;
            case 5: app.sortByPointers(); break;
            case 6: cout << "Exiting..."; return 0;
            default: cout << "Invalid choice!\n";
        }
    }
}
