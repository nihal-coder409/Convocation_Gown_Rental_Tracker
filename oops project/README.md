# Convocation Gown Rental Tracker

A beginner-friendly C++ console project for managing college convocation gown rentals.

## Features
- Gowns are available in S, M, L and XL sizes.
- Rent a gown by size; the desk selects the first available gown.
- View all gowns or filter by size.
- Return a gown and calculate a late penalty.
- Show a rental summary and currently-out count.
- Exceptions handle unavailable gowns and invalid operations.

## Compile and run (Windows / VS Code terminal)
Open the project folder in VS Code, then run:

```powershell
g++ -std=c++17 main.cpp -o main.exe
.\main.exe
```

## Example workflow
1. Choose `3` to rent a gown.
2. Enter student name `Nihal`, size `M`, and `2` days.
3. The program assigns an available M gown and shows its ID and due day.
4. Choose `5` and move the simulated day forward, for example to day `5`.
5. Choose `1` to see overdue status, then choose `4` and enter the gown ID.
6. The fine is Rs. 50 for each day after the due day.

## Project concepts
- **Constant data members:** `rent` and `deposit` are `const`, so they cannot change after a Gown object is created.
- **Static data member:** `gownsOut` is shared by every Gown object and counts gowns currently rented.
- **Static function:** `Gown::getGownsOut()` returns that shared count.
- **Const functions:** getter functions and `showStatus()` do not modify the object.
- **Exception handling:** `throw` reports unavailable gowns or invalid returns; `try-catch` displays the error.
- **Array of objects:** `GownDesk` contains an array of eight `Gown` objects.
- **Late penalty:** Rs. 50 per day after the due day.
