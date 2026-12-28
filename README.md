# OOP Assignment
**Topic:** Event Management  
**Title:** Concert & Ticketing Management System  
**Description:** A console-based C++ application for managing concerts and booking tickets, built to demonstrate Object-Oriented Programming (OOP), dynamic memory management, file persistence, and CRUD operations.

---

## OOP Concepts Used
- **Encapsulation:** Private and protected member attributes (`id`, `capacity`, `ticketsSold`, `revenue`, `basePrice`, `VIPRate`, `buyerName`) are restricted from direct external modification and accessed safely through public getters and setters with strict input validation.
- **Abstraction:** Hides internal implementation details behind clean interfaces - menus interact with `Ticket*` pointers via `getTier()`, `getFinalPrice()`, and `displayTicket()` without knowing subclass pricing logic, while CSV helpers (`loadConcertsData()`, `saveAllConcerts()`, `loadTicketsData()`, `saveAllTickets()`) and validation utilities (`getValidatedInt()`, `getValidatedDate()`) abstract away file parsing and stream error handling.
- **Inheritance:** `Ticket` serves as a base class defining shared ticket attributes and behaviors, while `StandardTicket` and `VIPTicket` inherit from `Ticket` (`: public Ticket`) to reuse core fields and extend tier-specific pricing and perks.
- **Polymorphism:** Achieved at runtime using `virtual` functions (`getTier()`, `getFinalPrice()`, `displayTicket()`) through a base-class pointer array (`Ticket**`), as well as compile-time function overloading (`Ticket::displayTicket`) and operator overloading (`Concert::operator+=`).

---

## Features
1. **Add Concert** - Create a new concert event with auto-incremented ID and CSV persistence.
2. **View Concerts** - Display all available concerts, seat availability, and total revenue summary, with full detail inspection by Concert ID.
3. **Search Concert** - Find concerts by Concert ID, concert title, artist name, or exact date (`YYYY-MM-DD`).
4. **Update Concert** - Edit concert details or capacity using a temporary copy (`Concert tempConcert`) before saving or discarding changes.
5. **Cancel Concert** - Remove a concert from the system and automatically cancel/refund all associated tickets.
6. **Book Ticket** - Purchase a `Standard` or `VIP` ticket, dynamically resizing the polymorphic ticket array and updating concert revenue.
7. **View / Cancel Booking** - View summary rows, inspect full itemized ticket receipts, or cancel individual bookings with automatic seat and revenue restoration.

---

## How to Run
Compile and run the program using `g++`:

    g++ main.cpp -o concert_app
    ./concert_app

*(On Windows PowerShell/CMD, run `.\concert_app.exe`.)*

---

## Core OOP & C++ Requirements

| # | Requirement | Implementation in Code |
|---|---|---|
| **1** | **Base Classes** | • `class Concert` - manages concert details (`id`, `title`, `artist`, `date`, `capacity`, `ticketsSold`, `basePrice`, `VIPRate`, `revenue`).<br>• `class Ticket` - base ticket class (`ticketId`, `concertId`, `buyerName`, `basePrice`). |
| **2** | **2 Derived Classes** | • `class StandardTicket : public Ticket` - standard tier pricing (`basePrice`).<br>• `class VIPTicket : public Ticket` - VIP tier pricing (`basePrice * VIPRate`) and extended VIP perks receipt output. |
| **3** | **Single Object & Array of Objects** | • **Single Objects:** `Concert newConcert(...)` in `addConcertMenu()`, `Concert summary;` in `viewConcertMenu()` & `viewTicketMenu()`, and `Concert tempConcert(...)` in `updateConcertMenu()`.<br>• **Arrays of Objects:** Dynamic array `Concert* ptr = new Concert[totalConcerts]` and dynamic polymorphic pointer array `Ticket** ptr = new Ticket*[totalTickets]`. |
| **4** | **Default, Parameterized & Copy Constructors** | • **Default:** `Concert()`, `Ticket()`, `StandardTicket()`, `VIPTicket()`<br>• **Parameterized:** `Concert(int id, ...)`, `Ticket(int ticketId, ...)`, `StandardTicket(...)`, `VIPTicket(...)`<br>• **Copy:** `Concert(const Concert &other)` (invoked via `Concert tempConcert(concertsPtr[idx]);` in `updateConcertMenu()`). |
| **5** | **Destructors** | • `~Concert()`<br>• `virtual ~Ticket()` (ensures proper derived object cleanup when deleting via base `Ticket*` pointers)<br>• `~StandardTicket()` and `~VIPTicket()` |
| **6** | **Friend Function & Friend Class** | • **Friend Functions:** `friend void printConcertRow(Concert &, bool, bool, bool, bool);` and `friend void displayConcertDetails(Concert &);` inside `Concert`.<br>• **Friend Class:** `friend class Ticket;` inside `Concert` (grants `Ticket::displayTicket()` direct access to `title`, `artist`, and `date`). |
| **7** | **Overloaded Function & Overloaded Operator** | • **Overloaded Function:** `Ticket::displayTicket(Concert* concertsPtr, int totalConcerts)` (full receipt) vs. `Ticket::displayTicket(Concert &c)` (compact summary row by `ticketId`).<br>• **Overloaded Operator:** `Concert& operator+=(const Concert &other)` (used as `summary += concertsPtr[i];` to accumulate total seats sold, capacity, and revenue). |
| **8** | **`new` and `delete`** | • **Allocations:** `new Concert[...]`, `new Ticket*[...]`, `new StandardTicket(...)`, `new VIPTicket(...)`, and `new int[totalConcerts]` (`foundIndices`).<br>• **Deallocations:** Paired `delete` and `delete[]` calls during dynamic array resizing, concert/ticket cancellation, search cleanup, and exit cleanup in `main()`. |
| **9** | **`->` and `(*).` Pointer Access** | • **`->` Operator:** `ticketsPtr[i]->displayTicket(...)`, `newTicket->getFinalPrice()`, `ticket->getTicketId()`<br>• **`(*).` Syntax:** `(*ticketsPtr[i]).getTicketId() == targetId` inside `findTicketIndexById()`. |
| **10** | **CRUD Operations** | • **Create:** `addConcertMenu()`, `bookTicketMenu()` + `appendConcert()`, `appendTicket()`<br>• **Read:** `viewConcertMenu()`, `searchConcertMenu()`, `viewTicketMenu()` + `loadConcertsData()`, `loadTicketsData()`<br>• **Update:** `updateConcertMenu()` + `saveAllConcerts()`<br>• **Delete:** `cancelConcertMenu()`, `viewTicketMenu()` (Option 2: Cancel booking) + `saveAllConcerts()`, `saveAllTickets()` |

---

## Bonus Criteria

| # | Bonus Feature | Implementation in Code |
|---|---|---|
| **11** | **Virtual Functions (Polymorphism)** | Declared `virtual` in `Ticket` and overridden in `StandardTicket` & `VIPTicket`:<br>• `virtual string getTier()`<br>• `virtual float getFinalPrice()`<br>• `virtual void displayTicket(Concert* concertsPtr, int totalConcerts)` |

---

## Main Menu & General Application Features

- **Add:** `addConcertMenu()`, `bookTicketMenu()`
- **Edit:** `updateConcertMenu()`
- **Delete:** `cancelConcertMenu()`, `viewTicketMenu()` (ticket cancellation)
- **Display & Lookup:** `viewConcertMenu()`, `searchConcertMenu()`, `viewTicketMenu()`, `findConcertIndexById()`, `findTicketIndexById()`
- **Input Validation:** `getValidatedInt()`, `getValidatedFloat()`, `getValidatedChar()`, `getValidatedString()`, `getValidatedDate()`
- **Main Loop:** `while (isRunning)` in `main()` supporting `W`/`S` navigation, `E` confirm, and `Q` quit, alongside sub-menu loops until the user chooses to return.