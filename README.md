# Help Desk Ticket Manager

A menu-driven console application written in **C** that manages IT help desk support tickets using a **linked-list queue**. Tickets are served first-come, first-served, but **urgent tickets move ahead of normal ones**. Tickets are loaded from a text file when the program starts and saved back when it closes, so nothing is lost between runs.

## Features

- **Add tickets** with a name, issue description and priority (urgent or normal)
- **Priority handling:** urgent tickets are placed ahead of normal tickets but stay in arrival order among themselves
- **Serve** the next ticket, or **preview** it without removing it
- **View** the full queue in the order tickets will be served
- **Search** for a ticket by ID and see its position in line
- **Statistics:** total, urgent and normal tickets waiting
- **File persistence:** loads from and saves to `tickets.txt`
- **Input validation:** invalid lines in the file (bad format, invalid ID, unknown priority, duplicate ID) are skipped with a message, and menu input is checked so the program never crashes on bad input
- **Memory safe:** every ticket is allocated with `malloc` and freed on exit (verified leak-free with Valgrind)

## Concepts Used

- Structs and pointers
- Singly linked list implementing a queue (front and rear pointers)
- Dynamic memory allocation (`malloc` / `free`)
- File input/output (`fopen`, `fgets`, `sscanf`, `fprintf`)
- Modular code split into a header file and source files

## Project Structure

```
help-desk-ticket-manager/
├── src/
│   ├── main.c            # Menu, user input and program flow
│   ├── ticket_queue.c    # Queue operations, search, statistics, file I/O
│   └── ticket_queue.h    # Data structures and function declarations
├── tickets.txt           # Sample ticket data
├── CMakeLists.txt        # Build file for CLion / CMake
├── Makefile              # Build file for gcc + make
└── README.md
```

## Building and Running

### Option 1: gcc (terminal)

```bash
gcc -std=c11 -Wall -Wextra -o helpdesk src/main.c src/ticket_queue.c
./helpdesk
```

Or, if you have `make`:

```bash
make
./helpdesk
```

On Windows, run `helpdesk.exe` instead of `./helpdesk`.

### Option 2: CLion

1. Open the project folder in CLion (it will detect `CMakeLists.txt`).
2. Go to **Run → Edit Configurations** and set **Working directory** to the project folder, so the program can find `tickets.txt`.
3. Click **Run**.

## Data File Format

Each line of `tickets.txt` is one ticket:

```
id,name,priority,issue
```

- `id`: a positive whole number, unique for every ticket
- `name`: the person who submitted the ticket
- `priority`: `U` for urgent or `N` for normal
- `issue`: a short description (no commas)

Example:

```
101,Alex,N,Cannot connect to campus Wi-Fi
103,Emma,U,Laptop will not turn on before exam
```

## Sample Run

```
Welcome to the Help Desk Ticket Manager
Loaded 5 ticket(s) from tickets.txt.

===== Help Desk Ticket Manager =====
 1. Add a ticket
 2. Serve next ticket
 3. View next ticket
 4. View all tickets
 5. Search by ticket ID
 6. Show statistics
 7. Save and quit
Choose an option (1-7): 4
------------------------------------------------------------
  ID    Type    Name            Issue
  #103  URGENT  Emma            Laptop will not turn on before exam
  #105  URGENT  Nora            Lost access to course website
  #101  normal  Alex            Cannot connect to campus Wi-Fi
  #102  normal  Sam             Forgot email password
  #104  normal  Liam            Printer shows paper jam error
------------------------------------------------------------

Choose an option (1-7): 2
Now serving:
  #103  URGENT  Emma            Laptop will not turn on before exam
Tickets still waiting: 4

Choose an option (1-7): 5
Ticket ID to find: 104
  #104  normal  Liam            Printer shows paper jam error
Position in line: 4 of 4

Choose an option (1-7): 7
Saved 4 ticket(s) to tickets.txt.
Goodbye!
```

## How the Priority Queue Works

New tickets are inserted into the linked list based on their priority:

- A **normal** ticket is added at the **rear** of the queue.
- An **urgent** ticket is inserted **right after the last urgent ticket**, which places it ahead of every normal ticket while keeping urgent tickets in the order they arrived.

Serving a ticket always removes the node at the **front** of the list, so both operations stay simple and efficient.

## Possible Future Improvements

- Track the time each ticket was submitted and show how long it has been waiting
- Allow closing or editing a ticket that is not at the front of the queue
- Add more priority levels (low, medium, high)
