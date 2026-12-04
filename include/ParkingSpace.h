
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

#ifndef PARKINGSPACE_H
#define PARKINGSPACE_H

#include <iostream>
#include <string>
#include "Vehicle.h"

using namespace std;

class ParkingSpace {
private:
    int spaceID;
    bool isOccupied;
    bool isEVReserved;
    Vehicle* parkedVehicle;

public:
    // Default constructor
    ParkingSpace() {
        this->spaceID = 0;
        this->isOccupied = false;
        this->isEVReserved = false;
        this->parkedVehicle = nullptr;
    }

    // Parameterized constructor
    ParkingSpace(int id, bool evReserved) {
        this->spaceID = id;
        this->isOccupied = false;
        this->isEVReserved = evReserved;
        this->parkedVehicle = nullptr;
    }

    // Getters
    int getSpaceID() const {
        return this->spaceID;
    }

    bool getIsOccupied() const {
        return this->isOccupied;
    }

    bool getIsEVReserved() const {
        return this->isEVReserved;
    }

    Vehicle* getParkedVehicle() const {
        return this->parkedVehicle;
    }

    // Setters
    void setSpaceID(int id) {
        this->spaceID = id;
    }

    bool setIsOccupied(bool occupied) {
        if (!occupied) {
            this->removeVehicle();
            return true;
        }

        // A space cannot be occupied without a vehicle.
        return this->parkedVehicle != nullptr;
    }

    bool setIsEVReserved(bool reserved) {
        // Do not reserve a space for EVs if a non-EV
        // vehicle is already parked there.
        if (reserved && this->parkedVehicle != nullptr &&
            !this->parkedVehicle->requiresEVSpace()) {
            return false;
        }

        this->isEVReserved = reserved;
        return true;
    }

    bool setParkedVehicle(Vehicle* vehicle) {
        if (vehicle == nullptr) {
            this->removeVehicle();
            return true;
        }

        return this->parkVehicle(vehicle);
    }

    // Park a vehicle
    bool parkVehicle(Vehicle* vehicle) {
        if (this->isOccupied || vehicle == nullptr) {
            return false;
        }

        if (this->isEVReserved && !vehicle->requiresEVSpace()) {
            cout << "Error: This space is reserved for electric vehicles."
                 << endl;
            return false;
        }

        this->parkedVehicle = vehicle;
        this->isOccupied = true;

        return true;
    }

    // Remove a vehicle
    void removeVehicle() {
        this->parkedVehicle = nullptr;
        this->isOccupied = false;
    }

    // Display parking space information
    void displayInfo() const {
        cout << "Space ID: " << this->spaceID << endl;
        cout << "Occupied: "
             << (this->isOccupied ? "Yes" : "No") << endl;
        cout << "EV Reserved: "
             << (this->isEVReserved ? "Yes" : "No") << endl;

        if (this->parkedVehicle != nullptr) {
            cout << "Parked Vehicle: "
                 << this->parkedVehicle->getPlateNumber() << endl;
        }
    }
};

#endif

