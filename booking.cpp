#include <iostream>
#include <stack>
#include <queue>
using namespace std;

// ---------------- MOVIE LIST (ARRAY) ----------------
string movies[] = {"Avengers", "Inception", "Interstellar", "Titanic"};
int movieCount = 4;

// ---------------- SEATS (2D ARRAY) ----------------
int seats[4][5] = {0};

// ---------------- STACK (BOOKING HISTORY) ----------------
stack<string> bookingHistory;

// ---------------- QUEUE (CUSTOMERS) ----------------
queue<string> customerQueue;

// ---------------- LINEAR SEARCH ----------------
int linearSearch(string name) {
    for (int i = 0; i < movieCount; i++) {
        if (movies[i] == name) {
            return i;
        }
    }
    return -1;
}

// ---------------- BUBBLE SORT ----------------
void sortMovies() {
    for (int i = 0; i < movieCount - 1; i++) {
        for (int j = 0; j < movieCount - i - 1; j++) {
            if (movies[j] > movies[j + 1]) {
                swap(movies[j], movies[j + 1]);
            }
        }
    }
}

// ---------------- SHOW MOVIES ----------------
void showMovies() {
    cout << "\n🎬 Available Movies:\n";
    for (int i = 0; i < movieCount; i++) {
        cout << i + 1 << ". " << movies[i] << endl;
    }
}

// ---------------- SHOW SEATS ----------------
void showSeats(int m) {
    cout << "\n💺 Seat Layout (0 = Free, 1 = Booked):\n";
    for (int i = 0; i < 5; i++) {
        cout << "Seat " << i + 1 << " : " << seats[m][i] << endl;
    }
}

// ---------------- BOOK TICKET ----------------
void bookTicket(int m, int seat) {
    if (seats[m][seat] == 0) {
        seats[m][seat] = 1;

        string record = movies[m] + " | Seat " + to_string(seat + 1);
        bookingHistory.push(record);

        cout << "\n✅ Booking Confirmed!\n";
        cout << "Ticket: " << record << endl;
    } else {
        cout << "\n❌ Seat already booked! Try another seat.\n";
    }
}

// ---------------- PAUSE SCREEN ----------------
void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// ---------------- MAIN FUNCTION ----------------
int main() {
    int choice;

    while (true) {
        cout << "\n=====================================\n";
        cout << "   MOVIE TICKET BOOKING SYSTEM\n";
        cout << "   (DSA MINI PROJECT IN C++)\n";
        cout << "=====================================\n";

        cout << "1. Show Movies\n";
        cout << "2. Sort Movies\n";
        cout << "3. Add Customer (Queue)\n";
        cout << "4. Book Ticket\n";
        cout << "5. View Seat Status\n";
        cout << "6. View Booking History (Stack)\n";
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        // Fix input buffer issue
        cin.ignore();

        // ---------------- CASE 1 ----------------
        if (choice == 1) {
            showMovies();
            pauseScreen();
        }

        // ---------------- CASE 2 ----------------
        else if (choice == 2) {
            sortMovies();
            cout << "\nMovies sorted successfully!\n";
            pauseScreen();
        }

        // ---------------- CASE 3 (QUEUE) ----------------
        else if (choice == 3) {
            string name;
            cout << "Enter customer name: ";
            getline(cin, name);

            customerQueue.push(name);
            cout << name << " added to queue.\n";
            pauseScreen();
        }

        // ---------------- CASE 4 (BOOKING) ----------------
        else if (choice == 4) {
            string movieName;
            cout << "Enter movie name: ";
            getline(cin, movieName);

            int index = linearSearch(movieName);

            if (index == -1) {
                cout << "\n❌ Movie not found!\n";
                pauseScreen();
                continue;
            }

            showSeats(index);

            int seat;
            cout << "Enter seat number (1-5): ";
            cin >> seat;
            cin.ignore();

            if (seat < 1 || seat > 5) {
                cout << "\n❌ Invalid seat number!\n";
            } else {
                bookTicket(index, seat - 1);
            }

            pauseScreen();
        }

        // ---------------- CASE 5 ----------------
        else if (choice == 5) {
            int m;
            showMovies();

            cout << "\nSelect movie number: ";
            cin >> m;
            cin.ignore();

            if (m >= 1 && m <= movieCount) {
                showSeats(m - 1);
            } else {
                cout << "\n❌ Invalid choice!\n";
            }

            pauseScreen();
        }

        // ---------------- CASE 6 (STACK) ----------------
        else if (choice == 6) {
            cout << "\n📜 Booking History:\n";

            if (bookingHistory.empty()) {
                cout << "No bookings yet.\n";
            } else {
                stack<string> temp = bookingHistory;

                while (!temp.empty()) {
                    cout << temp.top() << endl;
                    temp.pop();
                }
            }

            pauseScreen();
        }

        // ---------------- EXIT ----------------
        else if (choice == 7) {
            cout << "\nExiting system... Thank you!\n";
            break;
        }

        // ---------------- INVALID ----------------
        else {
            cout << "\n❌ Invalid choice!\n";
            pauseScreen();
        }
    }

    return 0;
}