#include <stdio.h>
#include <stdlib.h>
#define MAX 5   // Maximum number of jobs in queue

int queue[MAX];
int front = -1, rear = -1;

// Function to check if queue is full
int isFull() {
    return (rear == MAX - 1);
}

// Function to check if queue is empty
int isEmpty() {
    return (front == -1 || front > rear);
}

// Function to add job to the queue
void addJob(int jobID) {
    if (isFull()) {
        printf("\nQueue is FULL! Cannot add new job.\n");
        return;
    }

    if (front == -1)
        front = 0;
    rear++;
    queue[rear] = jobID;
    printf("Job %d added successfully.\n", jobID);
}

// Function to delete job from the queue
void deleteJob() {
    if (isEmpty()) {
        printf("\nQueue is EMPTY! No job to delete.\n");
        return;
    }

    printf("Job %d processed and removed from queue.\n", queue[front]);
    front++;

    if (front > rear)
        front = rear = -1; // Reset queue when empty
}

// Function to display current jobs
void displayQueue() {
    if (isEmpty()) {
        printf("\nNo jobs in the queue.\n");
        return;
    }

    printf("\nCurrent Jobs in Queue: ");
    for (int i = front; i <= rear; i++)
        printf("%d ", queue[i]);
    printf("\n");
}

// Main function
int main() {
    int choice, jobID;

    printf("=== Job Queue Simulation (FCFS) ===\n");

    while (1) {
        printf("\n1. Add Job");
        printf("\n2. Delete Job");
        printf("\n3. Display Queue");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter Job ID: ");
            scanf("%d", &jobID);
            addJob(jobID);
            break;

        case 2:
            deleteJob();
            break;

        case 3:
            displayQueue();
            break;

        case 4:
            printf("Exiting Job Queue Simulation.\n");
            exit(0);

        default:
            printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
