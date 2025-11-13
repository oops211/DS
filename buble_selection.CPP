#include <iostream>
using namespace std;

// Function for Selection Sort
void selectionSort(float arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }
        // Swap
        float temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;   
    }
}

// Function for Bubble Sort
void bubbleSort(float arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap
                float temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to display top 5 scores
void displayTopFive(float arr[], int n) {
    cout << "\nTop Five Scores:\n";
    int count = 0;
    for (int i = n - 1; i >= 0 && count < 5; i--) {
        cout << arr[i] << " ";
        count++;
    }
    cout << endl;
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    float percentages[n];
    cout << "Enter percentage of each student:\n";
    for (int i = 0; i < n; i++) {
        cin >> percentages[i];
    }

    int choice;
    cout << "\nChoose Sorting Method:\n1. Selection Sort\n2. Bubble Sort\nEnter choice: ";
    cin >> choice;

    if (choice == 1) {
        selectionSort(percentages, n);
        cout << "\nArray sorted using Selection Sort.\n";
    } else if (choice == 2) {
        bubbleSort(percentages, n);
        cout << "\nArray sorted using Bubble Sort.\n";
    } else {
        cout << "Invalid choice!\n";
        return 0;
    }

    cout << "Sorted percentages in ascending order:\n";
    for (int i = 0; i < n; i++) {
        cout << percentages[i] << " ";
    }
    cout << endl;

    // Display top five scores
    displayTopFive(percentages, n);

    return 0;
}
