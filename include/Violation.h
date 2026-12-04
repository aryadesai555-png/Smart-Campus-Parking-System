
/*
Name : Arya Desai

Subject : Data Structures with Data Science II

Semester : Fall 2026

Description :
This project implements a Smart Campus Parking and Permit Management
System using C++. It manages vehicles, parking permits, parking lots,
parking spaces, violations, and waitlists. It also demonstrates
object-oriented programming, inheritance, polymorphism, templates,
and data structures.

References:
1. ChatGPT - Assistance with debugging
2. Stack Overflow - Troubleshooting references
3. Course Lecture Notes - Concepts and implementation guidance
   covered during lectures.
*/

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
    // Default constructor
    Violation()
        : violationID(0),
          plateNumber(""),
          description(""),
          fineAmount(0.0),
          violationDate("") {}

    // Parameterized constructor
    Violation(int id, string plate, string details,
              double fine, string date)
        : violationID(id),
          plateNumber(plate),
          description(details),
          fineAmount(fine >= 0 ? fine : 0.0),
          violationDate(date) {}

    // Copy constructor
    Violation(const Violation& other)
        : violationID(other.violationID),
          plateNumber(other.plateNumber),
          description(other.description),
          fineAmount(other.fineAmount),
          violationDate(other.violationDate) {}

    // Copy assignment operator
    Violation& operator=(const Violation& other) {
        if (this != &other) {
            this->violationID = other.violationID;
            this->plateNumber = other.plateNumber;
            this->description = other.description;
            this->fineAmount = other.fineAmount;
            this->violationDate = other.violationDate;
        }

        return *this;
    }

    // Getters
    int getViolationID() const {
        return this->violationID;
    }

    string getPlateNumber() const {
        return this->plateNumber;
    }

    string getDescription() const {
        return this->description;
    }

    double getFineAmount() const {
        return this->fineAmount;
    }

    string getViolationDate() const {
        return this->violationDate;
    }

    // Setters
    void setViolationID(int id) {
        this->violationID = id;
    }

    void setPlateNumber(string plate) {
        this->plateNumber = plate;
    }

    void setDescription(string details) {
        this->description = details;
    }

    void setFineAmount(double fine) {
        if (fine >= 0) {
            this->fineAmount = fine;
        }
    }

    void setViolationDate(string date) {
        this->violationDate = date;
    }

    // Display violation information
    void displayInfo() const {
        cout << "Violation ID: " << this->violationID << endl;
        cout << "Vehicle Plate: " << this->plateNumber << endl;
        cout << "Description: " << this->description << endl;
        cout << "Fine Amount: $" << this->fineAmount << endl;
        cout << "Violation Date: " << this->violationDate << endl;
    }

    // Compare violations by fine amount
    bool operator>(const Violation& other) const {
        return this->fineAmount > other.fineAmount;
    }
};

// Global stream insertion operator (non-friend)
inline ostream& operator<<(ostream& out, const Violation& v) {
    out << "Violation ID: " << v.getViolationID()
        << " | Plate: " << v.getPlateNumber()
        << " | Fine: $" << v.getFineAmount();

    return out;
}

#endif

