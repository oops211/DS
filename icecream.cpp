#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    Node* next;
};

class LinkedList {
    Node* head;
public:
    LinkedList() { head = NULL; }

    void insert(string name) {
        Node* newNode = new Node;
        newNode->name = name;
        newNode->next = head;
        head = newNode;
    }

    bool search(string name) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->name == name)
                return true;
            temp = temp->next;
        }
        return false;
    }

    void display() {
        Node* temp = head;
        if (!temp) {
            cout << "Empty Set\n";
            return;
        }
        while (temp != NULL) {
            cout << temp->name << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    // Get intersection (both Vanilla and Butterscotch)
    LinkedList intersection(LinkedList& other) {
        LinkedList result;
        Node* temp = head;
        while (temp != NULL) {
            if (other.search(temp->name))
                result.insert(temp->name);
            temp = temp->next;
        }
        return result;
    }

    // Get union (Vanilla or Butterscotch)
    LinkedList unionSet(LinkedList& other) {
        LinkedList result;
        Node* temp = head;
        while (temp != NULL) {
            result.insert(temp->name);
            temp = temp->next;
        }
        temp = other.head;
        while (temp != NULL) {
            if (!result.search(temp->name))
                result.insert(temp->name);
            temp = temp->next;
        }
        return result;
    }

    // Get symmetric difference (only one flavor, not both)
    LinkedList symmetricDifference(LinkedList& other) {
        LinkedList result;
        Node* temp = head;
        while (temp != NULL) {
            if (!other.search(temp->name))
                result.insert(temp->name);
            temp = temp->next;
        }
        temp = other.head;
        while (temp != NULL) {
            if (!search(temp->name))
                result.insert(temp->name);
            temp = temp->next;
        }
        return result;
    }

    // Count nodes in a list
    int count() {
        int c = 0;
        Node* temp = head;
        while (temp != NULL) {
            c++;
            temp = temp->next;
        }
        return c;
    }
};

int main() {
    LinkedList vanilla, butterscotch;
    int n, total;
    string name;

    cout << "Enter total number of students in class: ";
    cin >> total;

    cout << "\nEnter number of students who like Vanilla: ";
    cin >> n;
    cout << "Enter names:\n";
    for (int i = 0; i < n; i++) {
        cin >> name;
        vanilla.insert(name);
    }

    cout << "\nEnter number of students who like Butterscotch: ";
    cin >> n;
    cout << "Enter names:\n";
    for (int i = 0; i < n; i++) {
        cin >> name;
        butterscotch.insert(name);
    }

    cout << "\nSet A (Vanilla Lovers): ";
    vanilla.display();
    cout << "Set B (Butterscotch Lovers): ";
    butterscotch.display();

    LinkedList both = vanilla.intersection(butterscotch);
    LinkedList either = vanilla.symmetricDifference(butterscotch);
    LinkedList unionSet = vanilla.unionSet(butterscotch);

    cout << "\n(a) Students who like both Vanilla and Butterscotch:\n";
    both.display();

    cout << "\n(b) Students who like either Vanilla or Butterscotch but not both:\n";
    either.display();

    int neither = total - unionSet.count();
    cout << "\n(c) Number of students who like neither Vanilla nor Butterscotch: " << neither << endl;

    return 0;
}
