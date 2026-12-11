#ifndef GOWN_DESK_H
#define GOWN_DESK_H

#include "Gown.h"
#include "Rental.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
using namespace std;

class GownDesk {
private:
    Gown gowns[8] = {
        Gown(101, "S", 100, 300), Gown(102, "S", 100, 300),
        Gown(201, "M", 120, 350), Gown(202, "M", 120, 350),
        Gown(203, "M", 120, 350), Gown(301, "L", 140, 400),
        Gown(302, "L", 140, 400), Gown(401, "XL", 160, 450)
    };

    Rental* records[100];
    int recordCount;
    int today;
    const double penaltyPerDay;

public:
    GownDesk() : recordCount(0), today(1), penaltyPerDay(50.0) {
        for (int i = 0; i < 100; ++i) records[i] = nullptr;
    }

    ~GownDesk() {
        for (int i = 0; i < recordCount; ++i) delete records[i];
    }

    void setToday(int day) {
        if (day < 1) throw invalid_argument("Day must be 1 or greater.");
        today = day;
    }

    int getToday() const { return today; }

    void showAllGowns() const {
        cout << "\\n--- GOWN STATUS (Today: Day " << today << ") ---\\n";
        for (const Gown& gown : gowns) gown.showStatus(today);
        cout << "Total gowns currently out: " << Gown::getGownsOut() << "\\n";
    }

    void showBySize(const string& wantedSize) const {
        bool found = false;
        cout << "\\nGowns of size " << wantedSize << ":\\n";
        for (const Gown& gown : gowns) {
            if (gown.getSize() == wantedSize) {
                gown.showStatus(today);
                found = true;
            }
        }
        if (!found) cout << "No gowns found for this size.\\n";
    }

    void rentBySize(const string& size, const string& student, int days) {
        if (days < 1) throw invalid_argument("Rental days must be at least 1.");
        if (recordCount >= 100) throw runtime_error("Rental record limit reached.");

        for (Gown& gown : gowns) {
            if (gown.getSize() == size && gown.isAvailable()) {
                gown.rentGown(student, today, days);
                records[recordCount++] = new Rental(
                    gown.getId(), gown.getSize(), student, today, today + days
                );
                cout << "\\nRental successful!\\n";
                cout << "Gown ID: " << gown.getId() << "\\n";
                cout << "Rent: Rs. " << gown.rent
                     << " | Refundable deposit: Rs. " << gown.deposit << "\\n";
                cout << "Due day: " << today + days << "\\n";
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
                    if (records[i]->gownId == id && !records[i]->returned) {
                        records[i]->returned = true;
                        records[i]->penalty = fine;
                        break;
                    }
                }
                cout << "\\nGown returned successfully.\\n";
                cout << "Late return penalty: Rs. " << fine << "\\n";
                return;
            }
        }
        throw runtime_error("Invalid gown ID.");
    }

    void showRentalSummary() const {
        cout << "\\n========== RENTAL SUMMARY ==========\\n";
        cout << left << setw(8) << "ID" << setw(8) << "Size"
             << setw(18) << "Student" << setw(10) << "Rent day"
             << setw(10) << "Due day" << "Status / Fine\\n";
        for (int i = 0; i < recordCount; ++i) {
            const Rental& r = *records[i];
            cout << left << setw(8) << r.gownId << setw(8) << r.size
                 << setw(18) << r.student.substr(0, 16)
                 << setw(10) << r.rentDay << setw(10) << r.dueDay;
            if (r.returned) cout << "Returned | Rs. " << r.penalty;
            else if (today > r.dueDay) cout << "OVERDUE";
            else cout << "Out";
            cout << "\\n";
        }
        if (recordCount == 0) cout << "No rentals recorded yet.\\n";
        cout << "Currently out: " << Gown::getGownsOut() << "\\n";
        cout << "Penalty rate: Rs. " << penaltyPerDay << " per late day\\n";
        cout << "====================================\\n";
    }
};

#endif
