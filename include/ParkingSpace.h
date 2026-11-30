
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
    ParkingSpace()
        : spaceID(0), isOccupied(false),
          isEVReserved(false), parkedVehicle(nullptr) {}

    ParkingSpace(int id, bool evReserved)
        : spaceID(id), isOccupied(false),
          isEVReserved(evReserved), parkedVehicle(nullptr) {}

    int getSpaceID() const {
        return spaceID;
    }

    bool getIsOccupied() const {
        return isOccupied;
    }

    bool getIsEVReserved() const {
        return isEVReserved;
    }

    Vehicle* getParkedVehicle() const {
        return parkedVehicle;
    }

    bool parkVehicle(Vehicle* vehicle) {
        if (isOccupied || vehicle == nullptr) {
            return false;
        }

        if (isEVReserved && !vehicle->requiresEVSpace()) {
            cout << "Error: This space is reserved for electric vehicles." << endl;
            return false;
        }

        parkedVehicle = vehicle;
        isOccupied = true;

        return true;
    }

    void removeVehicle() {
        parkedVehicle = nullptr;
        isOccupied = false;
    }

    void displayInfo() const {
        cout << "Space ID: " << spaceID << endl;
        cout << "Occupied: " << (isOccupied ? "Yes" : "No") << endl;
        cout << "EV Reserved: " << (isEVReserved ? "Yes" : "No") << endl;

        if (parkedVehicle != nullptr) {
            cout << "Parked Vehicle: "
                 << parkedVehicle->getPlateNumber() << endl;
        }
    }
};

#endif

