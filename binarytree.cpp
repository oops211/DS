#include <iostream>
using namespace std;

// Node structure for BST
struct Node {
    int data;
    Node* left;
    Node* right;
};

// Function to create a new node
Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->left = newNode->right = nullptr;
    return newNode;
}

// Function to insert a new node into the BST
Node* insert(Node* root, int value) {
    if (root == nullptr)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

// Function to display inorder traversal (sorted order)
void inorder(Node* root) {
    if (root != nullptr) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

// Function to find the height (longest path) in the tree
int findHeight(Node* root) {
    if (root == nullptr)
        return 0;
    int leftHeight = findHeight(root->left);
    int rightHeight = findHeight(root->right);
    return max(leftHeight, rightHeight) + 1;
}

// Function to find minimum value in the BST
int findMin(Node* root) {
    if (root == nullptr) {
        cout << "Tree is empty!" << endl;
        return -1;
    }
    while (root->left != nullptr)
        root = root->left;
    return root->data;
}

// Function to mirror (swap left and right pointers)
void mirror(Node* root) {
    if (root == nullptr)
        return;
    mirror(root->left);
    mirror(root->right);
    swap(root->left, root->right);
}

// Function to search a value in BST
bool search(Node* root, int key) {
    if (root == nullptr)
        return false;
    if (root->data == key)
        return true;
    else if (key < root->data)
        return search(root->left, key);
    else
        return search(root->right, key);
}

// Main Function
int main() {
    Node* root = nullptr;
    int choice, value, n;

    cout << "Enter number of initial nodes: ";
    cin >> n;

    cout << "Enter " << n << " values: ";
    for (int i = 0; i < n; i++) {
        cin >> value;
        root = insert(root, value);
    }

    do {
        cout << "\n========= Binary Search Tree Menu =========";
        cout << "\n1. Insert New Node";
        cout << "\n2. Display Inorder Traversal";
        cout << "\n3. Find Number of Nodes in Longest Path (Height)";
        cout << "\n4. Find Minimum Value";
        cout << "\n5. Mirror the Tree";
        cout << "\n6. Search for a Value";
        cout << "\n7. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value to insert: ";
            cin >> value;
            root = insert(root, value);
            cout << "Node inserted successfully.\n";
            break;

        case 2:
            cout << "Inorder Traversal: ";
            inorder(root);
            cout << endl;
            break;

        case 3:
            cout << "Number of nodes in longest path (height): " << findHeight(root) << endl;
            break;

        case 4:
            cout << "Minimum value in the tree: " << findMin(root) << endl;
            break;

        case 5:
            mirror(root);
            cout << "Tree mirrored successfully.\n";
            break;

        case 6:
            cout << "Enter value to search: ";
            cin >> value;
            if (search(root, value))
                cout << "Value " << value << " found in the tree.\n";
            else
                cout << "Value " << value << " not found.\n";
            break;

        case 7:
            cout << "Exiting program.\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}
