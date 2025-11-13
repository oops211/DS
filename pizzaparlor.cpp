#include <iostream>
#define MAX 5   // Maximum number of orders (You can change M as needed)
using namespace std;

class PizzaParlor {
    int orders[MAX];
    int front, rear;

public:
    PizzaParlor() {
        front = -1;
        rear = -1;
    }

    // Function to check if queue is full
    bool isFull() {
        return (rear + 1) % MAX == front;
    }

    // Function to check if queue is empty
    bool isEmpty() {
        return (front == -1);
    }

    // Function to add job/order to queue
    void addOrder(int orderID) {
        if (isFull()) {
            cout << "Queue Full! Cannot accept more orders.\n";
            return;
        }

        if (front == -1)
            front = 0;
        rear = (rear + 1) % MAX;
        orders[rear] = orderID;

        cout << "Order " << orderID << " added successfully.\n";
    }

    // Function to delete job/order from queue
    void serveOrder() {
        if (isEmpty()) {
            cout << "No orders to serve!\n";
            return;
        }

        cout << "Order " << orders[front] << " served.\n";

        if (front == rear) {
            // Only one element
            front = rear = -1;
        } else {
            front = (front + 1) % MAX;
        }
    }

    // Display all current orders
    void displayOrders() {
        if (isEmpty()) {
            cout << "No pending orders!\n";
            return;
        }

        cout << "Pending Orders: ";
        int i = front;
        while (true) {
            cout << orders[i] << " ";
            if (i == rear)
                break;
            i = (i + 1) % MAX;
        }
        cout << endl;
    }
};

// Main function
int main() {
    PizzaParlor p;
    int choice, id;

    cout << "------ Pizza Parlor Order Queue Simulation ------\n";

    do {
        cout << "\n1. Add New Order";
        cout << "\n2. Serve Order";
        cout << "\n3. Display Pending Orders";
        cout << "\n4. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Order ID: ";
                cin >> id;
                p.addOrder(id);
                break;

            case 2:
                p.serveOrder();
                break;

            case 3:
                p.displayOrders();
                break;

            case 4:
                cout << "Exiting system...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}
