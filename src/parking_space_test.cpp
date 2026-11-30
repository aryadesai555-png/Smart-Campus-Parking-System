#include <iostream>
#include "ParkingSpace.h"
using namespace std;

int main() {

    Car car("IL1234", "Toyota", "Camry");

    ParkingSpace space1(101, false);
    ParkingSpace space2(102, true);

    cout << "\n--- Available Parking Space ---\n";
    space1.displayInfo();

    cout << "\n--- Parking a Vehicle ---\n";

    if (space1.parkVehicle(&car)) {
        cout << "Vehicle parked successfully!\n";
    } else {
        cout << "Unable to park vehicle.\n";
    }

    space1.displayInfo();

    cout << "\n--- Removing Vehicle ---\n";
    space1.removeVehicle();
    space1.displayInfo();

    cout << "\n--- EV Reserved Space ---\n";
    space2.displayInfo();

    return 0;
}

