#ifndef RENTAL_H
#define RENTAL_H

#include <string>
using namespace std;

// Stores the record of one rental transaction.
class Rental {
public:
    int gownId;
    string size;
    string student;
    int rentDay;
    int dueDay;
    bool returned;
    double penalty;

    Rental(int id, string gownSize, string name, int start, int due)
        : gownId(id), size(gownSize), student(name), rentDay(start),
          dueDay(due), returned(false), penalty(0.0) {}
};

#endif
