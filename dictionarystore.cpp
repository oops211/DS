#include <iostream>
#include <string>
using namespace std;

// Node structure for BST
struct Node {
    string keyword;
    string meaning;
    Node* left;
    Node* right;
};

// Function to create a new node
Node* createNode(string key, string mean) {
    Node* newNode = new Node;
    newNode->keyword = key;
    newNode->meaning = mean;
    newNode->left = newNode->right = nullptr;
    return newNode;
}

// Function to insert a new keyword
Node* insert(Node* root, string key, string mean) {
    if (root == nullptr)
        return createNode(key, mean);

    if (key < root->keyword)
        root->left = insert(root->left, key, mean);
    else if (key > root->keyword)
        root->right = insert(root->right, key, mean);
    else
        cout << "Keyword already exists.\n";
    return root;
}

// Function to display dictionary in ascending order
void displayAscending(Node* root) {
    if (root != nullptr) {
        displayAscending(root->left);
        cout << root->keyword << " : " << root->meaning << endl;
        displayAscending(root->right);
    }
}

// Function to display dictionary in descending order
void displayDescending(Node* root) {
    if (root != nullptr) {
        displayDescending(root->right);
        cout << root->keyword << " : " << root->meaning << endl;
        displayDescending(root->left);
    }
}

// Function to find the minimum node (used in delete)
Node* findMin(Node* root) {
    while (root && root->left != nullptr)
        root = root->left;
    return root;
}

// Function to delete a keyword
Node* deleteNode(Node* root, string key) {
    if (root == nullptr) {
        cout << "Keyword not found.\n";
        return root;
    }

    if (key < root->keyword)
        root->left = deleteNode(root->left, key);
    else if (key > root->keyword)
        root->right = deleteNode(root->right, key);
    else {
        // Node with one or no child
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        } 
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Node with two children
        Node* temp = findMin(root->right);
        root->keyword = temp->keyword;
        root->meaning = temp->meaning;
        root->right = deleteNode(root->right, temp->keyword);
    }
    return root;
}

// Function to update a meaning
void updateMeaning(Node* root, string key) {
    if (root == nullptr) {
        cout << "Keyword not found.\n";
        return;
    }

    if (key < root->keyword)
        updateMeaning(root->left, key);
    else if (key > root->keyword)
        updateMeaning(root->right, key);
    else {
        cout << "Enter new meaning for " << key << ": ";
        cin.ignore();
        getline(cin, root->meaning);
        cout << "Meaning updated successfully.\n";
    }
}

// Function to search keyword and count comparisons
int searchKeyword(Node* root, string key) {
    int comparisons = 0;
    while (root != nullptr) {
        comparisons++;
        if (root->keyword == key) {
            cout << "Keyword found: " << root->keyword 
                 << " -> " << root->meaning << endl;
            return comparisons;
        } else if (key < root->keyword)
            root = root->left;
        else
            root = root->right;
    }
    cout << "Keyword not found.\n";
    return comparisons;
}

// Function to find height (max comparisons)
int height(Node* root) {
    if (root == nullptr)
        return 0;
    int leftH = height(root->left);
    int rightH = height(root->right);
    return max(leftH, rightH) + 1;
}

// Main function
int main() {
    Node* root = nullptr;
    int choice;
    string key, mean;

    do {
        cout << "\n========= Dictionary Menu =========";
        cout << "\n1. Add New Keyword";
        cout << "\n2. Delete Keyword";
        cout << "\n3. Update Meaning";
        cout << "\n4. Display Ascending Order";
        cout << "\n5. Display Descending Order";
        cout << "\n6. Search Keyword";
        cout << "\n7. Show Maximum Comparisons Required";
        cout << "\n8. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter keyword: ";
            cin >> key;
            cout << "Enter meaning: ";
            cin.ignore();
            getline(cin, mean);
            root = insert(root, key, mean);
            break;

        case 2:
            cout << "Enter keyword to delete: ";
            cin >> key;
            root = deleteNode(root, key);
            break;

        case 3:
            cout << "Enter keyword to update: ";
            cin >> key;
            updateMeaning(root, key);
            break;

        case 4:
            cout << "\nDictionary in Ascending Order:\n";
            displayAscending(root);
            break;

        case 5:
            cout << "\nDictionary in Descending Order:\n";
            displayDescending(root);
            break;

        case 6:
            cout << "Enter keyword to search: ";
            cin >> key;
            cout << "Comparisons: " << searchKeyword(root, key) << endl;
            break;

        case 7:
            cout << "Maximum comparisons required: " << height(root) << endl;
            break;

        case 8:
            cout << "Exiting program.\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 8);

    return 0;
}
