#include <iostream>
#include "ParkingLot.h"
#include "Vehicle.h"

using namespace std;

int main() {
    ParkingLot lot(101, "Main Campus Lot");

    Car car("CAR123", "Toyota", "Camry");
    EV electricCar("EV456", "Tesla", "Model 3");
    Motorcycle bike("BIKE789", "Honda", "CB500");

    cout << "--- Adding Parking Spaces ---" << endl;

    lot.addSpace(1);
    lot.addSpace(2, true);
    lot.addSpace(3);

    cout << "\n--- Testing Vehicle Parking ---" << endl;

    cout << "Parking car in regular space: ";
    cout << (lot.parkVehicle(1, &car) ? "Success" : "Failed") << endl;

    cout << "\nParking motorcycle in EV space: ";
    cout << (lot.parkVehicle(2, &bike) ? "Success" : "Failed") << endl;

    cout << "\nParking electric vehicle in EV space: ";
    cout << (lot.parkVehicle(2, &electricCar) ? "Success" : "Failed") << endl;

    cout << "\n--- Occupancy Report ---" << endl;
    lot.displayOccupancyReport();

    cout << "\n--- All Parking Spaces ---" << endl;
    lot.displayAllSpaces();

    cout << "\n--- Removing Vehicle ---" << endl;
    lot.removeVehicle(1);

    cout << "\n--- Updated Occupancy Report ---" << endl;
    lot.displayOccupancyReport();

    return 0;
}
