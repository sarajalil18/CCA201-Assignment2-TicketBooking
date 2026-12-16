// ============================================================
// CST232 Assignment 2 - Part A (c)
// Online Ticket Booking System - WITHOUT synchronization
//
// Concurrency is simulated: a simple scheduler runs the steps
// (READ, CHECK, ACT) of several users in an interleaved order,
// like an OS switching between processes.
// ============================================================

#include <iostream>
#include <string>
using namespace std;

const int MAX_USERS = 50;
const int MAX_SEATS = 50;

// ---------- Shared resources (NOT protected) ----------
int totalSeats;
int ticketsAvailable;          // shared ticket counter
int seatOwner[MAX_SEATS];      // seat -> user number (0 = nobody)
int sharedCounter;             // used in the lost update demo

// ---------- Private data of each user (process) ----------
int seen[MAX_USERS + 1];       // value this user READ from ticketsAvailable
bool willBook[MAX_USERS + 1];  // result of this user's CHECK
int mySeat[MAX_USERS + 1];     // seat this user was told they got (-1 = none)

// Reset everything before a new run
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

// Execute ONE step of ONE user
// step 0 = READ, step 1 = CHECK, step 2 = ACT
void runStep(int user, int step) {
    if (step == 0) {
        // READ the shared counter
        seen[user] = ticketsAvailable;
        cout << "  User " << user << " READ  : tickets available = "
             << seen[user] << endl;
    }
    else if (step == 1) {
        // CHECK using the value that was read earlier
        if (seen[user] > 0) {
            willBook[user] = true;
            cout << "  User " << user << " CHECK : ticket available, will book" << endl;
        } else {
            willBook[user] = false;
            cout << "  User " << user << " CHECK : sold out, booking failed" << endl;
        }
    }
    else {
        // ACT: assign a seat and reduce the stock
        if (willBook[user] == true) {
            int seat = totalSeats - seen[user];   // seat chosen from the OLD value
            seatOwner[seat] = user;               // may overwrite another user
            ticketsAvailable = ticketsAvailable - 1;
            mySeat[user] = seat;
            cout << "  User " << user << " ACT   : BOOKING CONFIRMED, seat "
                 << seat + 1 << " (tickets now " << ticketsAvailable << ")" << endl;
        }
    }
}

// Show the final result and point out the problems
void showResult(int users) {
    int confirmed = 0;
    int emptySeats = 0;

    cout << "\n================ RESULT ================" << endl;
    for (int s = 0; s < totalSeats; s++) {
        int claims = 0;
        for (int u = 1; u <= users; u++) {
            if (mySeat[u] == s) {
                claims++;
            }
        }
        confirmed = confirmed + claims;

        string note = "";
        if (claims > 1) {
            note = "   <-- DOUBLE BOOKED!";
        }
        cout << "Seat " << s + 1 << " : final owner = ";
        if (seatOwner[s] == 0) {
            cout << "nobody";
            emptySeats++;
        } else {
            cout << "User " << seatOwner[s];
        }
        cout << " | users told they got it = " << claims << note << endl;
    }

    cout << "\nTickets originally available : " << totalSeats << endl;
    cout << "Bookings confirmed           : " << confirmed << endl;
    cout << "Tickets available (final)    : " << ticketsAvailable
         << "  (expected 0)" << endl;

    if (confirmed > totalSeats) {
        cout << ">> PROBLEM: " << confirmed << " tickets SOLD but only "
             << totalSeats << " existed (OVERSOLD)!" << endl;
    }
    if (emptySeats > 0 && ticketsAvailable <= 0) {
        cout << ">> PROBLEM: " << emptySeats
             << " seat(s) were overwritten/empty but the system says SOLD OUT!" << endl;
    }
    if (ticketsAvailable < 0) {
        cout << ">> PROBLEM: ticket counter is negative (data inconsistency)!" << endl;
    }
    if (confirmed == totalSeats && ticketsAvailable == 0 && emptySeats == 0) {
        cout << ">> No problem this time: every seat sold exactly once." << endl;
    }
}

// TEST 1: ticket booking with a simple scheduler
void ticketSimulation() {
    int seats, users, group;

    cout << "\nNumber of tickets (1-" << MAX_SEATS << ") : ";
    cin >> seats;
    cout << "Number of users   (1-" << MAX_USERS << ") : ";
    cin >> users;
    cout << "How many users run at the SAME time? (1 = no concurrency, "
         << users << " = all together) : ";
    cin >> group;

    // simple input checking
    if (seats < 1 || seats > MAX_SEATS) {
        seats = 5;
        cout << "Invalid tickets, using 5." << endl;
    }
    if (users < 1 || users > MAX_USERS) {
        users = 10;
        cout << "Invalid users, using 10." << endl;
    }
    if (group < 1 || group > users) {
        group = users;
        cout << "Invalid group, using " << users << "." << endl;
    }

    resetBooking(seats);

    cout << "\n========== TICKET BOOKING (NO SYNCHRONIZATION) ==========" << endl;
    cout << "Tickets: " << seats << " | Users: " << users
         << " | Running together: " << group << endl;

    // Scheduler: users are run in groups. Inside a group, the steps are
    // interleaved: everyone does READ, then everyone does CHECK, then ACT.
    for (int start = 1; start <= users; start = start + group) {
        int end = start + group - 1;
        if (end > users) {
            end = users;
        }
        cout << "\n--- Users " << start << " to " << end << " run concurrently ---" << endl;
        for (int step = 0; step < 3; step++) {
            for (int u = start; u <= end; u++) {
                runStep(u, step);
            }
        }
    }

    showResult(users);
}

// TEST 2: lost update on a shared counter
void lostUpdateDemo() {
    int procs, times;
    int temp[MAX_USERS + 1];

    cout << "\nNumber of processes (1-" << MAX_USERS << ") : ";
    cin >> procs;
    cout << "Increments per process : ";
    cin >> times;

    if (procs < 1 || procs > MAX_USERS) {
        procs = 4;
        cout << "Invalid, using 4 processes." << endl;
    }
    if (times < 1 || times > 20) {
        times = 5;
        cout << "Invalid, using 5 increments." << endl;
    }

    sharedCounter = 0;
    cout << "\n========== SHARED COUNTER (NO SYNCHRONIZATION) ==========" << endl;
    cout << procs << " processes x " << times << " increments each" << endl;

    for (int i = 1; i <= times; i++) {
        cout << "\n--- Round " << i << " ---" << endl;
        // every process READS the counter into its own variable first
        for (int p = 1; p <= procs; p++) {
            temp[p] = sharedCounter;
            cout << "  P" << p << " READ  counter = " << temp[p] << endl;
        }
        // then every process WRITES (old value + 1) back
        for (int p = 1; p <= procs; p++) {
            sharedCounter = temp[p] + 1;
            cout << "  P" << p << " WRITE counter = " << sharedCounter << endl;
        }
    }

    int expected = procs * times;
    cout << "\nExpected counter value : " << expected << endl;
    cout << "Actual counter value   : " << sharedCounter << endl;
    cout << "Updates lost           : " << expected - sharedCounter << endl;
    if (sharedCounter != expected) {
        cout << ">> PROBLEM: lost updates, data inconsistency detected!" << endl;
    }
}

int main() {
    int choice;

    do {
        cout << "\n=========================================" << endl;
        cout << " CONCURRENCY SIMULATION - NO SYNCHRONIZATION" << endl;
        cout << "=========================================" << endl;
        cout << "1. Online ticket booking (race condition)" << endl;
        cout << "2. Shared counter (lost update)" << endl;
        cout << "3. Exit" << endl;
        cout << "Choice : ";
        cin >> choice;

        if (choice == 1) {
            ticketSimulation();
        } else if (choice == 2) {
            lostUpdateDemo();
        }
    } while (choice != 3);

    cout << "\nPress Enter to close...";
    cin.ignore();
    cin.get();
    return 0;
}
