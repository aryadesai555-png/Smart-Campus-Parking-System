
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

#ifndef PERMIT_H
#define PERMIT_H

#include <iostream>
#include <string>

using namespace std;

class Permit {
private:
    string permitID;
    string plateNumber;
    string expirationDate;

public:
    // Default constructor
    Permit() {
        this->permitID = "";
        this->plateNumber = "";
        this->expirationDate = "";
    }

    // Parameterized constructor
    Permit(string permitID, string plateNumber, string expirationDate) {
        this->permitID = permitID;
        this->plateNumber = plateNumber;
        this->expirationDate = expirationDate;
    }

    // Virtual destructor
    virtual ~Permit() = default;

    // Getters
    string getPermitID() const {
        return this->permitID;
    }

    string getPlateNumber() const {
        return this->plateNumber;
    }

    string getExpirationDate() const {
        return this->expirationDate;
    }

    // Setters
    void setPermitID(string permitID) {
        this->permitID = permitID;
    }

    void setPlateNumber(string plateNumber) {
        this->plateNumber = plateNumber;
    }

    void setExpirationDate(string expirationDate) {
        this->expirationDate = expirationDate;
    }

    // Virtual functions
    virtual string getPermitType() const {
        return "General Permit";
    }

    virtual void displayInfo() const {
        cout << "Permit ID: " << this->permitID << endl;
        cout << "Plate Number: " << this->plateNumber << endl;
        cout << "Expiration Date: " << this->expirationDate << endl;
        cout << "Permit Type: " << this->getPermitType() << endl;
    }
};

// Student Permit
class StudentPermit : public Permit {
public:
    StudentPermit(string permitID, string plateNumber, string expirationDate)
        : Permit(permitID, plateNumber, expirationDate) {}

    string getPermitType() const override {
        return "Student Permit";
    }
};

// Faculty Permit
class FacultyPermit : public Permit {
public:
    FacultyPermit(string permitID, string plateNumber, string expirationDate)
        : Permit(permitID, plateNumber, expirationDate) {}

    string getPermitType() const override {
        return "Faculty Permit";
    }
};

// Visitor Permit
class VisitorPermit : public Permit {
public:
    VisitorPermit(string permitID, string plateNumber, string expirationDate)
        : Permit(permitID, plateNumber, expirationDate) {}

    string getPermitType() const override {
        return "Visitor Permit";
    }
};

#endif

