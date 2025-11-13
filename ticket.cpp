#include <iostream>
#include <cstdlib>
using namespace std;

struct Seat {
    int seatNo;
    bool booked;
    Seat* next;
    Seat* prev;
};

class Cinemax {
    Seat* head[10]; // 10 rows

public:
    Cinemax() {
        // Initialize all rows
        for (int i = 0; i < 10; i++) {
            head[i] = NULL;
            createRow(i);
        }
        randomBooking(); // some seats booked randomly
    }

    // Create 7 seats for each row
    void createRow(int row) {
        Seat* temp = NULL;
        for (int i = 1; i <= 7; i++) {
            Seat* newSeat = new Seat;
            newSeat->seatNo = i;
            newSeat->booked = false;
            newSeat->next = NULL;
            newSeat->prev = temp;

            if (head[row] == NULL)
                head[row] = newSeat;
            else
                temp->next = newSeat;

            temp = newSeat;
        }
    }

    // Randomly book a few seats
    void randomBooking() {
        for (int r = 0; r < 10; r++) {
            int num = rand() % 3 + 1; // randomly 1–3 seats booked per row
            for (int i = 0; i < num; i++) {
                int seatNo = rand() % 7 + 1;
                bookSeat(r + 1, seatNo, false);
            }
        }
    }

    // Book a seat
    void bookSeat(int row, int seatNo, bool showMsg = true) {
        if (row < 1 || row > 10 || seatNo < 1 || seatNo > 7) {
            cout << "Invalid row or seat number!\n";
            return;
        }

        Seat* temp = head[row - 1];
        while (temp != NULL) {
            if (temp->seatNo == seatNo) {
                if (temp->booked) {
                    if (showMsg) cout << "Seat already booked!\n";
                } else {
                    temp->booked = true;
                    if (showMsg) cout << "Seat booked successfully!\n";
                }
                return;
            }
            temp = temp->next;
        }
    }

    // Cancel a booking
    void cancelBooking(int row, int seatNo) {
        if (row < 1 || row > 10 || seatNo < 1 || seatNo > 7) {
            cout << "Invalid row or seat number!\n";
            return;
        }

        Seat* temp = head[row - 1];
        while (temp != NULL) {
            if (temp->seatNo == seatNo) {
                if (!temp->booked)
                    cout << "Seat is already free!\n";
                else {
                    temp->booked = false;
                    cout << "Booking cancelled successfully!\n";
                }
                return;
            }
            temp = temp->next;
        }
    }

    // Display available seats
    void displayAvailable() {
        cout << "\n========== AVAILABLE SEATS ==========\n";
        for (int r = 0; r < 10; r++) {
            cout << "Row " << r + 1 << ": ";
            Seat* temp = head[r];
            bool anyFree = false;
            while (temp != NULL) {
                if (!temp->booked) {
                    cout << temp->seatNo << " ";
                    anyFree = true;
                }
                temp = temp->next;
            }
            if (!anyFree)
                cout << "No seats available";
            cout << endl;
        }
        cout << "=====================================\n";
    }
};

int main() {
    Cinemax cinema;
    int choice, row, seat;

    while (true) {
        cout << "\n===== CINEMAX TICKET BOOKING MENU =====";
        cout << "\n1. Display Available Seats";
        cout << "\n2. Book a Seat";
        cout << "\n3. Cancel Booking";
        cout << "\n4. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cinema.displayAvailable();
                break;

            case 2:
                cout << "Enter Row (1-10): ";
                cin >> row;
                cout << "Enter Seat (1-7): ";
                cin >> seat;
                cinema.bookSeat(row, seat);
                break;

            case 3:
                cout << "Enter Row (1-10): ";
                cin >> row;
                cout << "Enter Seat (1-7): ";
                cin >> seat;
                cinema.cancelBooking(row, seat);
                break;

            case 4:
                cout << "Exiting system. Thank you!\n";
                return 0;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    }
}
