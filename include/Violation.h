#ifndef VIOLATION_H
#define VIOLATION_H

#include <iostream>
#include <string>
using namespace std;

class Violation {
private:
    int violationID;
    string plateNumber;
    string description;
    double fineAmount;
    string violationDate;

public:
    Violation()
        : violationID(0), plateNumber(""), description(""),
          fineAmount(0.0), violationDate("") {}

    Violation(int id, string plate, string details, double fine, string date)
        : violationID(id), plateNumber(plate), description(details),
          fineAmount(fine), violationDate(date) {}

    int getViolationID() const { return violationID; }
    string getPlateNumber() const { return plateNumber; }
    string getDescription() const { return description; }
    double getFineAmount() const { return fineAmount; }
    string getViolationDate() const { return violationDate; }

    void setViolationID(int id) { violationID = id; }
    void setPlateNumber(string plate) { plateNumber = plate; }
    void setDescription(string details) { description = details; }

    void setFineAmount(double fine) {
        if (fine >= 0) fineAmount = fine;
    }

    void setViolationDate(string date) { violationDate = date; }

    void displayInfo() const {
        cout << "Violation ID: " << violationID << endl;
        cout << "Vehicle Plate: " << plateNumber << endl;
        cout << "Description: " << description << endl;
        cout << "Fine Amount: $" << fineAmount << endl;
        cout << "Violation Date: " << violationDate << endl;
    }

    bool operator>(const Violation& other) const {
        return fineAmount > other.fineAmount;
    }
};

inline ostream& operator<<(ostream& out, const Violation& v) {
    out << "Violation ID: " << v.getViolationID()
        << " | Plate: " << v.getPlateNumber()
        << " | Fine: $" << v.getFineAmount();
    return out;
}

#endif
