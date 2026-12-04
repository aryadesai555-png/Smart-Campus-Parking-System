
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

#ifndef PARKINGLOT_H
#define PARKINGLOT_H

#include <iostream>
#include <string>
#include <vector>
#include "ParkingSpace.h"

using namespace std;

class ParkingLot {
private:
    int lotID;
    string lotName;
    vector<ParkingSpace> spaces;

public:
    // Default constructor
    ParkingLot() {
        this->lotID = 0;
        this->lotName = "Unnamed Lot";
    }

    // Parameterized constructor
    ParkingLot(int id, string name) {
        this->lotID = id;
        this->lotName = name;
    }

    // Getters
    int getLotID() const {
        return this->lotID;
    }

    string getLotName() const {
        return this->lotName;
    }

    const vector<ParkingSpace>& getSpaces() const {
        return this->spaces;
    }

    int getTotalSpaces() const {
        return static_cast<int>(this->spaces.size());
    }

    int getOccupiedSpaces() const {
        int occupied = 0;

        for (const ParkingSpace& space : this->spaces) {
            if (space.getIsOccupied()) {
                occupied++;
            }
        }

        return occupied;
    }

    int getAvailableSpaces() const {
        return this->getTotalSpaces() - this->getOccupiedSpaces();
    }

    // Setters
    void setLotID(int id) {
        this->lotID = id;
    }

    void setLotName(const string& name) {
        this->lotName = name;
    }

    // Add a new parking space
    bool addSpace(int spaceID, bool evReserved = false) {
        for (const ParkingSpace& space : this->spaces) {
            if (space.getSpaceID() == spaceID) {
                cout << "Error: Space ID already exists." << endl;
                return false;
            }
        }

        this->spaces.emplace_back(spaceID, evReserved);

        cout << "Parking space " << spaceID
             << " added successfully." << endl;

        return true;
    }

    // Find a parking space by ID
    ParkingSpace* findSpace(int spaceID) {
        for (ParkingSpace& space : this->spaces) {
            if (space.getSpaceID() == spaceID) {
                return &space;
            }
        }

        return nullptr;
    }

    // Park a vehicle in a specific space
    bool parkVehicle(int spaceID, Vehicle* vehicle) {
        ParkingSpace* space = this->findSpace(spaceID);

        if (space == nullptr) {
            cout << "Error: Parking space not found." << endl;
            return false;
        }

        if (space->parkVehicle(vehicle)) {
            cout << "Vehicle parked successfully in space "
                 << spaceID << "." << endl;
            return true;
        }

        cout << "Vehicle could not be parked in space "
             << spaceID << "." << endl;

        return false;
    }

    // Remove a vehicle from a specific space
    bool removeVehicle(int spaceID) {
        ParkingSpace* space = this->findSpace(spaceID);

        if (space == nullptr) {
            cout << "Error: Parking space not found." << endl;
            return false;
        }

        if (!space->getIsOccupied()) {
            cout << "Error: Space is already empty." << endl;
            return false;
        }

        space->removeVehicle();

        cout << "Vehicle removed from space "
             << spaceID << "." << endl;

        return true;
    }

    // Display all parking spaces
    void displayAllSpaces() const {
        cout << "\n--- Parking Lot Spaces ---" << endl;
        cout << "Lot: " << this->lotName << endl;

        if (this->spaces.empty()) {
            cout << "No parking spaces available." << endl;
            return;
        }

        for (const ParkingSpace& space : this->spaces) {
            cout << "\n";
            space.displayInfo();
        }
    }

    // Display occupancy report
    void displayOccupancyReport() const {
        cout << "\n--- Parking Lot Occupancy Report ---" << endl;
        cout << "Lot ID: " << this->lotID << endl;
        cout << "Lot Name: " << this->lotName << endl;
        cout << "Total Spaces: " << this->getTotalSpaces() << endl;
        cout << "Occupied Spaces: " << this->getOccupiedSpaces() << endl;
        cout << "Available Spaces: " << this->getAvailableSpaces() << endl;
    }
};

#endif

