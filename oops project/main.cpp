#include <iostream>
#include <limits>
#include "GownDesk.h"
using namespace std;

int main() {
    GownDesk desk;
    int choice;

    cout << "====================================\\n";
    cout << "   CONVOCATION GOWN RENTAL TRACKER\\n";
    cout << "====================================\\n";

    do {
        cout << "\\nCurrent simulated day: " << desk.getToday() << "\\n";
        cout << "\\n1. Show all gown status";
        cout << "\\n2. Show gowns by size";
        cout << "\\n3. Rent a gown";
        cout << "\\n4. Return a gown";
        cout << "\\n5. Change current day";
        cout << "\\n6. Rental summary";
        cout << "\\n0. Exit";
        cout << "\\nEnter choice: ";

        if (!(cin >> choice)) {
            cout << "Please enter a number.\\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\\n');
            continue;
        }

        try {
            if (choice == 1) {
                desk.showAllGowns();
            } else if (choice == 2) {
                string size;
                cout << "Enter size (S/M/L/XL): ";
                cin >> size;
                desk.showBySize(size);
            } else if (choice == 3) {
                string size, student;
                int days;
                cout << "Enter student name (one word): ";
                cin >> student;
                cout << "Enter gown size (S/M/L/XL): ";
                cin >> size;
                cout << "Rent for how many days? ";
                cin >> days;
                desk.rentBySize(size, student, days);
            } else if (choice == 4) {
                int id;
                cout << "Enter gown ID: ";
                cin >> id;
                desk.returnGown(id);
            } else if (choice == 5) {
                int day;
                cout << "Enter current day number (example: 5): ";
                cin >> day;
                desk.setToday(day);
                cout << "Current day updated.\\n";
            } else if (choice == 6) {
                desk.showRentalSummary();
            } else if (choice == 0) {
                cout << "Thank you for using the tracker!\\n";
            } else {
                cout << "Invalid choice. Try again.\\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\\n";
        }
    } while (choice != 0);

    return 0;
}
