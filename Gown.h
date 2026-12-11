#ifndef GOWN_H
#define GOWN_H

#include <iostream>
#include <string>
using namespace std;

class Gown {
private:
    int id;
    string size;
    bool available;
    string rentedBy;
    int dueDay;

    static int gownsOut;

public:
    const double rent;
    const double deposit;

    Gown(int gownId, string gownSize, double rentalRent, double securityDeposit)
        : id(gownId), size(gownSize), available(true), rentedBy(""), dueDay(0),
          rent(rentalRent), deposit(securityDeposit) {}

    int getId() const { return id; }
    string getSize() const { return size; }
    bool isAvailable() const { return available; }
    string getRentedBy() const { return rentedBy; }
    int getDueDay() const { return dueDay; }

    // const function: it reports status but does not change the gown.
    void showStatus(int today) const {
        cout << "Gown " << id << " | Size: " << size << " | ";
        if (available) {
            cout << "AVAILABLE\\n";
        } else if (today > dueDay) {
            cout << "OVERDUE | Rented by: " << rentedBy
                 << " | Due day: " << dueDay << "\\n";
        } else {
            cout << "OUT | Rented by: " << rentedBy
                 << " | Due day: " << dueDay << "\\n";
        }
    }

    void rentGown(const string& student, int today, int rentalDays) {
        if (!available) {
            throw runtime_error("This gown is not available.");
        }
        available = false;
        rentedBy = student;
        dueDay = today + rentalDays;
        ++gownsOut;
    }

    double returnGown(int today, double penaltyPerDay) {
        if (available) {
            throw runtime_error("This gown is not currently rented.");
        }
        int lateDays = (today > dueDay) ? today - dueDay : 0;
        double penalty = lateDays * penaltyPerDay;
        available = true;
        rentedBy = "";
        dueDay = 0;
        --gownsOut;
        return penalty;
    }

    static int getGownsOut() {
        return gownsOut;
    }
};

int Gown::gownsOut = 0;

#endif
