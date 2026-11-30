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
        permitID = "";
        plateNumber = "";
        expirationDate = "";
    }

    // Parameterized constructor
    Permit(string id, string plate, string expiry)
        : permitID(id), plateNumber(plate), expirationDate(expiry) {}

    virtual ~Permit() = default;

    // Getters
    string getPermitID() const {
        return permitID;
    }

    string getPlateNumber() const {
        return plateNumber;
    }

    string getExpirationDate() const {
        return expirationDate;
    }

    // Setters
    void setPermitID(string id) {
        permitID = id;
    }

    void setPlateNumber(string plate) {
        plateNumber = plate;
    }

    void setExpirationDate(string expiry) {
        expirationDate = expiry;
    }

    // Virtual functions
    virtual string getPermitType() const {
        return "General Permit";
    }

    virtual void displayInfo() const {
        cout << "Permit ID: " << permitID << endl;
        cout << "Plate Number: " << plateNumber << endl;
        cout << "Expiration Date: " << expirationDate << endl;
        cout << "Permit Type: " << getPermitType() << endl;
    }
};

// Student Permit
class StudentPermit : public Permit {
public:
    StudentPermit(string id, string plate, string expiry)
        : Permit(id, plate, expiry) {}

    string getPermitType() const override {
        return "Student Permit";
    }
};

// Faculty Permit
class FacultyPermit : public Permit {
public:
    FacultyPermit(string id, string plate, string expiry)
        : Permit(id, plate, expiry) {}

    string getPermitType() const override {
        return "Faculty Permit";
    }
};

// Visitor Permit
class VisitorPermit : public Permit {
public:
    VisitorPermit(string id, string plate, string expiry)
        : Permit(id, plate, expiry) {}

    string getPermitType() const override {
        return "Visitor Permit";
    }
};
#endif
