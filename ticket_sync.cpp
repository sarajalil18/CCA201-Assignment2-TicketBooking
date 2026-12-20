// Avengers: Doomsday Movie Night - Online Ticket Booking System
// SYNCHRONIZED version (mutex lock)
// Concurrency is simulated: a round-robin scheduler runs one step of
// each user / terminal at a time, like an OS switching between processes.
// Two mutexes, one per group of shared resources:
//		bookingMutex -> protects ticketsAvailable and seatOwner[]
//		salesMutex   -> protects totalSalesRecorded
// so booking and box office sales do not block each other.

#include <iostream>
#include <string>
using namespace std;

const int MAX_USERS = 50;
const int MAX_SEATS = 50;

// ------------------- Shared data ---------------------
int totalSeats;
int ticketsAvailable;
int seatOwner[MAX_USERS];
int totalSalesRecorded;

// ------------------- Mutex Lock ----------------------
struct Mutex {
	string name;
	bool locked;		// false = free, true = held
	int owner;			// who holds it (0 = nobody)
};

Mutex bookingMutex;
Mutex salesMutex;

void initMutex(Mutex &m, string name) {
	m.name = name;
	m.locked = false;
	m.owner = 0;
}

// lock(): enter the critical region.
// Returns true if the lock was taken, false if the caller must wait.
// (each simulated step runs without interruption, so this check-and-set
// is atomic, like a hardware test-and-set instruction.)
bool lock(Mutex &m, string who, int id) {
	if (m.locked == false) {
		m.locked = true;
		m.owner = id;
		cout << " " << who << " " << id << " LOCKS " << m.name << endl;
		return true;
	}
	cout << " " << who << " " << id << " WAITS for " << m.name
		 << " (held by " << who << " " << m.owner << ")" << endl;
	return false;
}

// unlock(): leave the critical region.
void unlock(Mutex &m, string who, int id) {
	m.locked = false;
	m.owner = 0;
	cout << " " << who << " " << id << " UNLOCKS " << m.name << endl;
}

// --------------- Data of each user's booking session ----------------
int seen[MAX_USERS + 1];		// seats left shown on the booking page
int mySeat[MAX_USERS + 1];		// seat the user got (-1 = none)
int pc[MAX_USERS + 1];			// next step of the user
// 0 = open booking page, 1 = select seat, 2 = pay
// 3 = lock(bookingMutex), 4 = critical section + unlock, 5 = done

void resetBooking(int seats) {
	totalSeats = seats;
	ticketsAvailable = seats;
	initMutex(bookingMutex, "bookingMutex");
	for (int s = 0; s < MAX_SEATS; s++) {
		seatOwner[s] = 0;
	}
	for (int u = 0; u <= MAX_USERS; u++) {
		seen[u] = 0;
		mySeat[u] = -1;
		pc[u] = 0;
	}
}

// bookSeat(user): runs the NEXT step of this user each time it is called
void bookSeat(int user) {
	if (pc[user] == 0) {
		// open booking page (outside the lock - only shows information)
		seen[user] = ticketsAvailable;
		cout << " User " << user << " opens the booking page. Seats left: " << seen[user] << endl;
		pc[user] = 1;
	}
	else if (pc[user] == 1) {
		// select seat
		if (seen[user] > 0) {
			cout << " User " << user << " selects a seat..." << endl;
			pc[user] = 2;
		} else {
			cout << " User " << user << ": Sorry, the movie night is sold out." << endl;
			pc[user] = 5;
		}
	}
	else if (pc[user] == 2) {
		// pay
		cout << " User " << user << " pays..." << endl;
		pc[user] = 3;
	}
	else if (pc[user] == 3) {
		// lock(bookingMutex) - enter critical region
		if (lock(bookingMutex, "User", user)) {
			pc[user] = 4;
		}
		// else: wait and try again on the next turn
	}
	else if (pc[user] == 4) {
		// === CRITICAL REGION ===
		// check again inside the lock - never trust the old value from the page
		if (ticketsAvailable > 0) {
			int seat = totalSeats - ticketsAvailable;
			seatOwner[seat] = user;
			ticketsAvailable = ticketsAvailable - 1;
			mySeat[user] = seat;
			cout << " User " << user << " payment successful. BOOKING CONFIRMED - Seat " << seat + 1 << " (Seats left: " << ticketsAvailable << ")" << endl;
		} else {
			cout << " User " << user << ": Sorry, the movie night is sold out." << endl;
		}
		// === END OF CRITICAL SECTION ===
		unlock(bookingMutex, "User", user);		// leave critical region
		pc[user] = 5;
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
		
		cout << " " << s + 1 << " | ";
		if (seatOwner[s] == 0) {
			cout << "nobody";
		} else {
			cout << "User " << seatOwner[s];
		}
		cout << " | " << claims << endl;
	}
	cout << "---------------------------------------------" << endl;
	cout << "Seats available at the start		: " << totalSeats << endl;
	cout << "Booking confirmations sent		: " << confirmed << endl;
	cout << "Seats remaining in system		: " << ticketsAvailable << endl;
}

void ticketBooking() {
	int seats, users, group;
	
	cout << "\nTotal seats available for the movie night (1-" << MAX_SEATS << ") : ";
	cin >> seats;
	cout << "Number of users trying to book (1-" << MAX_USERS << ") : ";
	cin >> users;
	cout << "Users booking at the same moment (1 = one at a time)	: ";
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

    cout << "\n===== AVENGERS: DOOMSDAY MOVIE NIGHT - BOOKING OPEN (MUTEX) =====" << endl;
    cout << "Seats: " << seats << " | Users: " << users << endl;

    for (int start = 1; start <= users; start = start + group) {
        int end = start + group - 1;
        if (end > users) {
            end = users;
        }
        cout << "\n--- Users " << start << " to " << end << " are booking now ---" << endl;

        // Round-robin scheduler: one step per user per turn, until all are done
        int finished = 0;
        int total = end - start + 1;
        while (finished < total) {
            for (int u = start; u <= end; u++) {
                if (pc[u] != 5) {
                    bookSeat(u);
                    if (pc[u] == 5) {
                        finished++;
                    }
                }
            }
        }
    }

    showReport(users);
}

// ---------------- Box office sales ----------------

void boxOfficeSales() {
    int terminals, sales;
    int temp[MAX_USERS + 1];
    int tpc[MAX_USERS + 1];
    // 0 = lock(salesMutex), 1 = read, 2 = update + save + unlock, 3 = done this round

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
    initMutex(salesMutex, "salesMutex");
    cout << "\n========= BOX OFFICE SALES RECORDS (MUTEX) =========" << endl;

    for (int i = 1; i <= sales; i++) {
        cout << "\n--- Sale round " << i << " ---" << endl;
        for (int t = 1; t <= terminals; t++) {
            tpc[t] = 0;
        }

        // Round-robin scheduler: recordSale() of each terminal, one step per turn
        int finished = 0;
        while (finished < terminals) {
            for (int t = 1; t <= terminals; t++) {
                if (tpc[t] == 0) {
                    // lock(salesMutex) - enter critical region
                    if (lock(salesMutex, "Terminal", t)) {
                        tpc[t] = 1;
                    }
                }
                else if (tpc[t] == 1) {
                    // CRITICAL SECTION - read
                    temp[t] = totalSalesRecorded;
                    cout << "  Terminal " << t << " reads total sales: " << temp[t] << endl;
                    tpc[t] = 2;
                }
                else if (tpc[t] == 2) {
                    // CRITICAL SECTION - update and save
                    totalSalesRecorded = temp[t] + 1;
                    cout << "  Terminal " << t << " saves total sales: " << totalSalesRecorded << endl;
                    unlock(salesMutex, "Terminal", t);   // leave critical region
                    tpc[t] = 3;
                    finished++;
                }
            }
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
        cout << "       (synchronized with mutex)" << endl;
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













