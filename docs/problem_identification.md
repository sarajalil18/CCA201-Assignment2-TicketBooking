Selected scenario
    The selected scenario is an online ticket booking system for the "Avengers: Doomsday Movie Night" cinema screening. Many customers use the system at the same time to book seats, and several box office terminals record the number of tickets sold. All of them depends on the same ticket and sales data, so they must be coordinated.

Processes involved
1. Customer booking sessions (users). Each user goes through three steps which are:
        Open the booking page and sees which seats are left
        Selects a seat
        Pays and connfirm
    However, many users run these steps at the same time.
2. Box office terminals. Each terminal processes ticket sales and updates the total sales record. Several terminals
   work at the same time.

Shared resources
1. `ticketsAvailable`
    Used by: All users
    Purpose: Number of seats left in the hall
2. `seatOwner[]`
    Used by: All users
    Purpose: Records which user owns each seat
3. `totalSalesRecorded`
    Used by: All terminals
    Purpose: Total tickets sold, recorded by the box office
4. Console output
    Used by: All users and terminals
    Purpose: Displays booking and sales messages

Potential concurrency problems
1. Race condition. A user reads `ticketsAvailable` when opening the bookinng page but only updates it after payment.
   If several users open the page before anyone pays, they all see the same number of seats left and all continue to book.
2. Overbooking and data inconsistencies. Because those users act on old information, they can be given the same
   seat, so the report shows more informations than seats. `ticketsAvailable` can drop below zero, and some seats stay empty while others are booked many times.
3. Lost update. In the box office, each terminal reads `totalSalesRecorded`, adds 1 and saves it. If several
   terminals read the same value before any of them saves, their updates overwrite each other. For example, 4 terminals making 5 sales each should record 20 tickets, but the system records only 5.
4. Inconsistent results. The totals in the system no longer match the real number of tickets sold, so the cinema
   cannot trust its records.

For example, imagine the cinema has ONLY 5 seats left for the movie night and 20 customers try to buy them AT THE SAME MOMENT. All 20 customers open the booking page before anyone has paid, so every customer sees "5 seats available" and goes ahead to payment. In the simulation, all 20 are given Seat 1, and the last customer overwrites the seat owner of the ealier ones. The system sends 20 bookking confirmations, `ticketsAvailable` drops to -15, and every confirmation is for Seat 1, while Seats 2 to 5 remains empty. Only one customer is recorded as the owner of Seat 1, so the other 19 customers hold a confirmation for a seat that is not theirs.

These problems happen because reading, checking, and updating the shared data are separate ateps and not one indivisible action. Synchronization is needed so that only one user or terminal can use the shared data at a time (a critical region).