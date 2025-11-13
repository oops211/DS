#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    string prn;
    Node* next;
};

class PinnacleClub {
    Node* head;

public:
    PinnacleClub() {
        head = NULL;
    }

    // Function to add President (first node)
    void addPresident() {
        Node* newNode = new Node;
        cout << "Enter President Name: ";
        cin >> newNode->name;
        cout << "Enter President PRN: ";
        cin >> newNode->prn;
        newNode->next = head;
        head = newNode;
        cout << "President added successfully!\n";
    }

    // Function to add Secretary (last node)
    void addSecretary() {
        Node* newNode = new Node;
        cout << "Enter Secretary Name: ";
        cin >> newNode->name;
        cout << "Enter Secretary PRN: ";
        cin >> newNode->prn;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newNode;
        }
        cout << "Secretary added successfully!\n";
    }

    // Function to add a normal member (between president and secretary)
    void addMember() {
        if (head == NULL) {
            cout << "Add president and secretary first!\n";
            return;
        }

        Node* newNode = new Node;
        cout << "Enter Member Name: ";
        cin >> newNode->name;
        cout << "Enter Member PRN: ";
        cin >> newNode->prn;

        Node* temp = head;
        while (temp->next->next != NULL)
            temp = temp->next;

        newNode->next = temp->next;
        temp->next = newNode;
        cout << "Member added successfully!\n";
    }

    // Function to delete the President
    void deletePresident() {
        if (head == NULL) {
            cout << "List empty!\n";
            return;
        }
        Node* temp = head;
        head = head->next;
        delete temp;
        cout << "President removed successfully!\n";
    }

    // Function to delete the Secretary
    void deleteSecretary() {
        if (head == NULL) {
            cout << "List empty!\n";
            return;
        }
        Node* temp = head;
        Node* prev = NULL;

        while (temp->next != NULL) {
            prev = temp;
            temp = temp->next;
        }

        if (prev != NULL)
            prev->next = NULL;
        else
            head = NULL;

        delete temp;
        cout << "Secretary removed successfully!\n";
    }

    // Function to delete a member by PRN
    void deleteMember(string prn) {
        if (head == NULL) {
            cout << "List empty!\n";
            return;
        }

        Node* temp = head;
        Node* prev = NULL;

        while (temp != NULL && temp->prn != prn) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Member not found!\n";
            return;
        }

        if (prev != NULL)
            prev->next = temp->next;
        else
            head = temp->next;

        delete temp;
        cout << "Member deleted successfully!\n";
    }

    // Function to count total members
    int countMembers() {
        int count = 0;
        Node* temp = head;
        while (temp != NULL) {
            count++;
            temp = temp->next;
        }
        return count;
    }

    // Function to display all members
    void display() {
        if (head == NULL) {
            cout << "No members in the club!\n";
            return;
        }

        cout << "\n--- Club Member List ---\n";
        Node* temp = head;
        int i = 1;
        while (temp != NULL) {
            cout << i++ << ". Name: " << temp->name << " | PRN: " << temp->prn << "\n";
            temp = temp->next;
        }
        cout << "Total Members: " << countMembers() << endl;
    }

    // Function to concatenate two divisions
    void concatenate(PinnacleClub& B) {
        if (head == NULL) {
            head = B.head;
            return;
        }
        Node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = B.head;
        cout << "Lists concatenated successfully!\n";
    }
};

int main() {
    PinnacleClub A, B;
    int choice;
    string prn;

    while (true) {
        cout << "\n--- Pinnacle Club Menu ---";
        cout << "\n1. Add President";
        cout << "\n2. Add Secretary";
        cout << "\n3. Add Member";
        cout << "\n4. Delete President";
        cout << "\n5. Delete Secretary";
        cout << "\n6. Delete Member";
        cout << "\n7. Display Members";
        cout << "\n8. Count Members";
        cout << "\n9. Concatenate Two Divisions";
        cout << "\n10. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: A.addPresident(); break;
            case 2: A.addSecretary(); break;
            case 3: A.addMember(); break;
            case 4: A.deletePresident(); break;
            case 5: A.deleteSecretary(); break;
            case 6: cout << "Enter PRN to delete: "; cin >> prn; A.deleteMember(prn); break;
            case 7: A.display(); break;
            case 8: cout << "Total Members: " << A.countMembers() << endl; break;
            case 9: 
                cout << "\nEnter data for Division B\n";
                B.addPresident();
                B.addMember();
                B.addSecretary();
                A.concatenate(B);
                A.display();
                break;
            case 10: return 0;
            default: cout << "Invalid choice!\n";
        }
    }
}
