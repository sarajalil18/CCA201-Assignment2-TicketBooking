// Avengers: Doomsday Movie Night - Online Ticket Booking System

#include <iostream>
#include <string>
using namespace std;

const int MAX_USERS = 50;
const int MAX_SEATS = 50;

// Shared data of the booking system
int totalSeats;
int ticketsAvailable;
int seatOwner[MAX_SEATS];
int totalSalesRecorded;

// Data of each user's booking session
int seen[MAX_USERS + 1];
bool willBook[MAX_USERS + 1];
int mySeat[MAX_USERS + 1];

void resetBooking(int seats) {
    totalSeats = seats;
    ticketsAvailable = seats;
    for (int s = 0; s < MAX_SEATS; s++) {
        seatOwner[s] = 0;
    }
    for (int u = 0; u <= MAX_USERS; u++) {
        seen[u] = 0;
        willBook[u] = false;
        mySeat[u] = -1;
    }
}

// One step of one user's booking session
// step 0 = open booking page, step 1 = select seat, step 2 = pay and confirm
void runStep(int user, int step) {
    if (step == 0) {
        seen[user] = ticketsAvailable;
        cout << "  User " << user << " opens the booking page. Seats left: "
             << seen[user] << endl;
    }
    else if (step == 1) {
        if (seen[user] > 0) {
            willBook[user] = true;
            cout << "  User " << user << " selects a seat and proceeds to payment..." << endl;
        } else {
            willBook[user] = false;
            cout << "  User " << user << ": Sorry, the movie night is sold out." << endl;
        }
    }
    else {
        if (willBook[user] == true) {
            int seat = totalSeats - seen[user];
            seatOwner[seat] = user;
            ticketsAvailable = ticketsAvailable - 1;
            mySeat[user] = seat;
            cout << "  User " << user << " payment successful. BOOKING CONFIRMED - Seat "
                 << seat + 1 << "  (Seats left: " << ticketsAvailable << ")" << endl;
        }
    }
}

void showReport(int users) {
    int confirmed = 0;

    cout << "\n=============== BOOKING REPORT ===============" << endl;
    cout << "Seat | Assigned to | Confirmations sent" << endl;
    cout << "---------------------------------------------" << endl;
    for (int s = 0; s < totalSeats; s++) {
        int claims = 0;
        for (int u = 1; u <= users; u++) {
            if (mySeat[u] == s) {
                claims++;
            }
        }
        confirmed = confirmed + claims;

        cout << "  " << s + 1 << "  | ";
        if (seatOwner[s] == 0) {
            cout << "nobody";
        } else {
            cout << "User " << seatOwner[s];
        }
        cout << " | " << claims << endl;
    }
    cout << "---------------------------------------------" << endl;
    cout << "Seats available at the start   : " << totalSeats << endl;
    cout << "Booking confirmations sent     : " << confirmed << endl;
    cout << "Seats remaining in system      : " << ticketsAvailable << endl;
}

void ticketBooking() {
    int seats, users, group;

    cout << "\nTotal seats available for the movie night (1-" << MAX_SEATS << ") : ";
    cin >> seats;
    cout << "Number of users trying to book (1-" << MAX_USERS << ")           : ";
    cin >> users;
    cout << "Users booking at the same moment (1 = one at a time)       : ";
    cin >> group;

    if (seats < 1 || seats > MAX_SEATS) {
        seats = 5;
        cout << "Invalid seats, using 5." << endl;
    }
    if (users < 1 || users > MAX_USERS) {
        users = 10;
        cout << "Invalid users, using 10." << endl;
    }
    if (group < 1 || group > users) {
        group = users;
        cout << "Invalid number, using " << users << "." << endl;
    }

    resetBooking(seats);

    cout << "\n===== AVENGERS: DOOMSDAY MOVIE NIGHT - BOOKING OPEN =====" << endl;
    cout << "Seats: " << seats << " | Users: " << users << endl;

    for (int start = 1; start <= users; start = start + group) {
        int end = start + group - 1;
        if (end > users) {
            end = users;
        }
        cout << "\n--- Users " << start << " to " << end << " are booking now ---" << endl;
        for (int step = 0; step < 3; step++) {
            for (int u = start; u <= end; u++) {
                runStep(u, step);
            }
        }
    }

    showReport(users);
}

void boxOfficeSales() {
    int terminals, sales;
    int temp[MAX_USERS + 1];

    cout << "\nNumber of box office terminals (1-" << MAX_USERS << ") : ";
    cin >> terminals;
    cout << "Sales processed per terminal (1-20)       : ";
    cin >> sales;

    if (terminals < 1 || terminals > MAX_USERS) {
        terminals = 4;
        cout << "Invalid, using 4 terminals." << endl;
    }
    if (sales < 1 || sales > 20) {
        sales = 5;
        cout << "Invalid, using 5 sales." << endl;
    }

    totalSalesRecorded = 0;
    cout << "\n========= BOX OFFICE SALES RECORDS =========" << endl;

    for (int i = 1; i <= sales; i++) {
        cout << "\n--- Sale round " << i << " ---" << endl;
        for (int t = 1; t <= terminals; t++) {
            temp[t] = totalSalesRecorded;
            cout << "  Terminal " << t << " reads total sales: " << temp[t] << endl;
        }
        for (int t = 1; t <= terminals; t++) {
            totalSalesRecorded = temp[t] + 1;
            cout << "  Terminal " << t << " saves total sales: " << totalSalesRecorded << endl;
        }
    }

    cout << "\n=============== SALES SUMMARY ===============" << endl;
    cout << "Tickets sold by all terminals    : " << terminals * sales << endl;
    cout << "Total sales recorded in system   : " << totalSalesRecorded << endl;
}

int main() {
    int choice;

    do {
        cout << "\n=========================================" << endl;
        cout << "   AVENGERS: DOOMSDAY MOVIE NIGHT" << endl;
        cout << "      ONLINE TICKET BOOKING SYSTEM" << endl;
        cout << "=========================================" << endl;
        cout << "1. Book seats online" << endl;
        cout << "2. Box office sales records" << endl;
        cout << "3. Exit" << endl;
        cout << "Choice : ";
        cin >> choice;

        if (choice == 1) {
            ticketBooking();
        } else if (choice == 2) {
            boxOfficeSales();
        }
    } while (choice != 3);

    cout << "\nThank you. Press Enter to close...";
    cin.ignore();
    cin.get();
    return 0;
}