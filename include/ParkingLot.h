
#ifndef PARKINGLOT_H
#define PARKINGLOT_H

#include <iostream>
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
    ParkingLot()
        : lotID(0), lotName("Unnamed Lot") {}

    // Parameterized constructor
    ParkingLot(int id, string name)
        : lotID(id), lotName(name) {}

    // Getters
    int getLotID() const {
        return lotID;
    }

    string getLotName() const {
        return lotName;
    }

    const vector<ParkingSpace>& getSpaces() const {
        return spaces;
    }

    int getTotalSpaces() const {
        return static_cast<int>(spaces.size());
    }

    // Count occupied spaces
    int getOccupiedSpaces() const {
        int occupied = 0;

        for (const ParkingSpace& space : spaces) {
            if (space.getIsOccupied()) {
                occupied++;
            }
        }

        return occupied;
    }

    // Count available spaces
    int getAvailableSpaces() const {
        return getTotalSpaces() - getOccupiedSpaces();
    }

    // Add a new parking space
    bool addSpace(int spaceID, bool evReserved = false) {
        for (const ParkingSpace& space : spaces) {
            if (space.getSpaceID() == spaceID) {
                cout << "Error: Space ID already exists." << endl;
                return false;
            }
        }

        spaces.emplace_back(spaceID, evReserved);

        cout << "Parking space " << spaceID
             << " added successfully." << endl;

        return true;
    }

    // Find a parking space by ID
    ParkingSpace* findSpace(int spaceID) {
        for (ParkingSpace& space : spaces) {
            if (space.getSpaceID() == spaceID) {
                return &space;
            }
        }

        return nullptr;
    }

    // Park a vehicle in a specific space
    bool parkVehicle(int spaceID, Vehicle* vehicle) {
        ParkingSpace* space = findSpace(spaceID);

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
        ParkingSpace* space = findSpace(spaceID);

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
        cout << "Lot: " << lotName << endl;

        if (spaces.empty()) {
            cout << "No parking spaces available." << endl;
            return;
        }

        for (const ParkingSpace& space : spaces) {
            cout << "\n";
            space.displayInfo();
        }
    }

    // Display occupancy report
    void displayOccupancyReport() const {
        cout << "\n--- Parking Lot Occupancy Report ---" << endl;
        cout << "Lot ID: " << lotID << endl;
        cout << "Lot Name: " << lotName << endl;
        cout << "Total Spaces: " << getTotalSpaces() << endl;
        cout << "Occupied Spaces: " << getOccupiedSpaces() << endl;
        cout << "Available Spaces: " << getAvailableSpaces() << endl;
    }
};

#endif

