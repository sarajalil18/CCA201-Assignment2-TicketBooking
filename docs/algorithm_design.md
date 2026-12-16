Selected mechanism: Mutex Lock
    A mutex gives mutual exclusion. Only one user or terminal can hold the lock at a time, and the others wait.  We use two mutexes (one per shared resource group) so that booking and box office sales don't block each other.
    - `bookingMutex` protects ticketsAvailable, `seatOwner[]` and the booking output.
    - `salesMutex` protects `totalSalesRecorded`.

Critical sections
1. Booking: check `ticketsAvailable`, assign the seat, and decrease `ticketsAvailable`.
2. Box office: read `totalSalesRecorded`, add 1, and save it.

Key design change: in the unsynchronized version, a user reads the seat count when opening the page and acts on it later. In the synchronized version, the check is done again inside the lock, right before booking, so a user never relies on old information.

Pseudocode: customer booking
```
shared: ticketsAvailable, seatOwner[], totalSeats
mutex bookingMutex

function bookSeat(user):
    open booking page
    select seat
    pay

    lock(bookingMutex)  //enter critical region
    if ticketsAvailable > 0:
        seat = totalSeats - ticketsAvailable
        seatOwner[seat] = user
        ticketsAvailable = ticketsAvailable - 1
        print "payment successful. BOOKING CONFIRMED - Seat", seat + 1
    else:
        print "Sorry, the movie night is sold out."
    unlock(bookingMutex)    //leave critical region
```

Pseudocode: box office terminal
```
shared: totalSalesRecorded
mutex salesMutex

function recordSale(terminal):
    lock(salesMutex)
    tempt = totalSalesRecorded  //read
    totalSalesRecorded = temp + 1   //update and save
    unlock(salesMutex)
```

How the mutex solves each problem
1. Problem: Race condition
   Solution: Check, assign and update happen as one uninterrupted block

2. Problem: Overbooking/negative seats
   Solution: The check is repeated inside the lock, so `ticketsAvailable` never goes below 0

3. Problem: Same seat given twice
   Solution: Only one user at a time can pick the seat from `ticketsAvailable`

4. Problem: Lost update
   Solution: Read, add and save happen inside the lock, so 4 terminals x 5 sales gives 20

Deadlock and starvation
    - Deadlock is avoided because each function holds only one mutex at a time and always unlocks it. There is no 
      circular wait.
    - Starvation is unlikely because critical sections are very short, so every thread gets its turn.