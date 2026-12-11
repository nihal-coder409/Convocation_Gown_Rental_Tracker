# Convocation Gown Rental Tracker

A beginner-friendly C++ console application for managing college convocation gown rentals. This project is implemented in **one C++ source file: `main.cpp`**.

## Features

- Manage gowns in four sizes: S, M, L and XL.
- Rent the first available gown of a requested size.
- Display all gowns and their availability status.
- Display gowns filtered by size.
- Record the student name, rental day and due day.
- Return a gown using its gown ID.
- Calculate a late-return penalty of **Rs. 50 per late day**.
- Display a rental summary and the number of gowns currently rented.
- Handle unavailable gowns and invalid operations using exceptions.

## Files

```text
Convocation_Gown_Rental_Tracker/
├── main.cpp
└── README.md
```

## Requirements

- A C++ compiler such as **g++**
- C++11 or later (the commands below use C++17)
- VS Code or another code editor (optional)

## Compile and Run

Open a terminal in the folder containing `main.cpp`.

### Windows (PowerShell)

```powershell
g++ -std=c++17 main.cpp -o main.exe
.\main.exe
```

### Linux / macOS

```bash
g++ -std=c++17 main.cpp -o main
./main
```

## How to Use

When the program starts, a menu is displayed:

1. **Show all gown status** — displays every gown and whether it is available, out or overdue.
2. **Show gowns by size** — enter S, M, L or XL to see gowns of that size.
3. **Rent a gown** — enter the student's one-word name, gown size and rental duration in days. The program assigns an available gown and displays its ID, rent, deposit and due day.
4. **Return a gown** — enter the gown ID. The program calculates any late-return penalty.
5. **Change current day** — change the simulated day to test due dates and overdue returns.
6. **Rental summary** — displays rental records, due dates, return status and penalties.
0. **Exit** — closes the program.

### Example

Suppose a student rents an M-size gown on Day 1 for 2 days.

- The due day is Day 3.
- If the gown is returned on Day 3, the penalty is Rs. 0.
- If it is returned on Day 5, it is 2 days late.
- Penalty = 2 × Rs. 50 = **Rs. 100**.

## OOP Concepts Used

| Concept | How it is used |
|---|---|
| Classes and Objects | `Gown` and `GownDesk` classes represent gowns and the rental desk. |
| Constructor | Initializes each gown with an ID, size, rent and deposit. |
| Constant Data Members | `rent` and `deposit` are `const` members and cannot be changed after object creation. |
| Static Data Member | `gownsOut` is shared by all `Gown` objects and counts currently rented gowns. |
| Static Member Function | `Gown::getGownsOut()` returns the shared count. |
| Const Member Functions | Getter functions and `showStatus()` report information without modifying the object. |
| Array of Objects | `GownDesk` stores eight `Gown` objects in an array. |
| Exception Handling | `throw` reports errors; `try-catch` displays them without abruptly ending the program. |
| Late Penalty Calculation | The program charges Rs. 50 for each day after the due day. |

## Notes

- The current day is simulated by the user; the program does not read the real calendar date.
- Rental records are kept in memory while the program is running. They are not saved permanently to a database or file.
- Student names are entered as one word in this beginner version.
- Rent and deposit amounts are sample values for demonstration and can be adjusted in the source code.

## Author

**Nihal Saini**
