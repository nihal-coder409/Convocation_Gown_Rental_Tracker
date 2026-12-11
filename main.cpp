#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include <limits>
using namespace std;

class Gown {
private:
    int id;
    string size, rentedBy;
    bool available;
    int dueDay;
    static int gownsOut;

public:
    const double rent;
    const double deposit;

    Gown(int gownId, string gownSize, double r, double d)
        : id(gownId), size(gownSize), rentedBy(""), available(true),
          dueDay(0), rent(r), deposit(d) {}

    int getId() const { return id; }
    string getSize() const { return size; }
    bool isAvailable() const { return available; }

    void showStatus(int today) const {
        cout << "Gown " << id << " | Size: " << size << " | ";
        if (available) cout << "AVAILABLE\n";
        else if (today > dueDay)
            cout << "OVERDUE | Rented by: " << rentedBy << " | Due day: " << dueDay << "\n";
        else
            cout << "OUT | Rented by: " << rentedBy << " | Due day: " << dueDay << "\n";
    }

    void rentGown(const string& student, int today, int days) {
        if (!available) throw runtime_error("This gown is not available.");
        if (days < 1) throw invalid_argument("Rental days must be at least 1.");
        available = false;
        rentedBy = student;
        dueDay = today + days;
        ++gownsOut;
    }

    double returnGown(int today, double penaltyPerDay) {
        if (available) throw runtime_error("This gown is not currently rented.");
        int lateDays = (today > dueDay) ? today - dueDay : 0;
        double fine = lateDays * penaltyPerDay;
        available = true;
        rentedBy = "";
        dueDay = 0;
        --gownsOut;
        return fine;
    }

    static int getGownsOut() { return gownsOut; }
};

int Gown::gownsOut = 0;

struct Rental {
    int gownId;
    string size, student;
    int rentDay, dueDay;
    bool returned;
    double penalty;
};

class GownDesk {
private:
    Gown gowns[8] = {
        Gown(101, "S", 100, 300), Gown(102, "S", 100, 300),
        Gown(201, "M", 120, 350), Gown(202, "M", 120, 350),
        Gown(203, "M", 120, 350), Gown(301, "L", 140, 400),
        Gown(302, "L", 140, 400), Gown(401, "XL", 160, 450)
    };
    Rental records[100]{};
    int recordCount = 0;
    int today = 1;
    const double penaltyPerDay = 50.0;

public:
    int getToday() const { return today; }

    void setToday(int day) {
        if (day < 1) throw invalid_argument("Day must be 1 or greater.");
        today = day;
    }

    void showAllGowns() const {
        cout << "\n--- GOWN STATUS (Today: Day " << today << ") ---\n";
        for (const Gown& gown : gowns) gown.showStatus(today);
        cout << "Total gowns currently out: " << Gown::getGownsOut() << "\n";
    }

    void showBySize(const string& wantedSize) const {
        bool found = false;
        cout << "\nGowns of size " << wantedSize << ":\n";
        for (const Gown& gown : gowns) {
            if (gown.getSize() == wantedSize) {
                gown.showStatus(today);
                found = true;
            }
        }
        if (!found) cout << "No gowns found for this size.\n";
    }

    void rentBySize(const string& size, const string& student, int days) {
        if (days < 1) throw invalid_argument("Rental days must be at least 1.");
        if (recordCount >= 100) throw runtime_error("Rental record limit reached.");

        for (Gown& gown : gowns) {
            if (gown.getSize() == size && gown.isAvailable()) {
                gown.rentGown(student, today, days);
                records[recordCount++] = {
                    gown.getId(), gown.getSize(), student, today,
                    today + days, false, 0.0
                };
                cout << "\nRental successful!\n";
                cout << "Gown ID: " << gown.getId() << "\n";
                cout << "Rent: Rs. " << gown.rent
                     << " | Refundable deposit: Rs. " << gown.deposit << "\n";
                cout << "Due day: " << today + days << "\n";
                return;
            }
        }
        throw runtime_error("No available gown in this size.");
    }

    void returnGown(int id) {
        for (Gown& gown : gowns) {
            if (gown.getId() == id) {
                double fine = gown.returnGown(today, penaltyPerDay);
                for (int i = recordCount - 1; i >= 0; --i) {
                    if (records[i].gownId == id && !records[i].returned) {
                        records[i].returned = true;
                        records[i].penalty = fine;
                        break;
                    }
                }
                cout << "\nGown returned successfully.\n";
                cout << "Late return penalty: Rs. " << fine << "\n";
                return;
            }
        }
        throw runtime_error("Invalid gown ID.");
    }

    void showRentalSummary() const {
        cout << "\n========== RENTAL SUMMARY ==========\n";
        cout << left << setw(8) << "ID" << setw(8) << "Size"
             << setw(18) << "Student" << setw(10) << "Rent day"
             << setw(10) << "Due day" << "Status / Fine\n";

        for (int i = 0; i < recordCount; ++i) {
            const Rental& r = records[i];
            cout << left << setw(8) << r.gownId << setw(8) << r.size
                 << setw(18) << r.student.substr(0, 16)
                 << setw(10) << r.rentDay << setw(10) << r.dueDay;
            if (r.returned) cout << "Returned | Rs. " << r.penalty;
            else if (today > r.dueDay) cout << "OVERDUE";
            else cout << "Out";
            cout << "\n";
        }
        if (recordCount == 0) cout << "No rentals recorded yet.\n";
        cout << "Currently out: " << Gown::getGownsOut() << "\n";
        cout << "Penalty rate: Rs. " << penaltyPerDay << " per late day\n";
        cout << "====================================\n";
    }
};

int main() {
    GownDesk desk;
    int choice = -1;

    cout << "====================================\n";
    cout << "   CONVOCATION GOWN RENTAL TRACKER\n";
    cout << "====================================\n";

    do {
        cout << "\nCurrent simulated day: " << desk.getToday() << "\n";
        cout << "\n1. Show all gown status"
             << "\n2. Show gowns by size"
             << "\n3. Rent a gown"
             << "\n4. Return a gown"
             << "\n5. Change current day"
             << "\n6. Rental summary"
             << "\n0. Exit"
             << "\nEnter choice: ";

        if (!(cin >> choice)) {
            cout << "Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        try {
            if (choice == 1) desk.showAllGowns();
            else if (choice == 2) {
                string size;
                cout << "Enter size (S/M/L/XL): ";
                cin >> size;
                desk.showBySize(size);
            } else if (choice == 3) {
                string student, size;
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
                cout << "Enter current day number: ";
                cin >> day;
                desk.setToday(day);
                cout << "Current day updated.\n";
            } else if (choice == 6) desk.showRentalSummary();
            else if (choice == 0) cout << "Thank you for using the tracker!\n";
            else cout << "Invalid choice. Try again.\n";
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);

    return 0;
}
