
#include <iostream>
#include "ParkingSpace.h"
#include "Vehicle.h"

using namespace std;

int main() {
    Car car("IL1234", "Toyota", "Camry");
    EV electricCar("IL5678", "Tesla", "Model 3");
    Motorcycle motorcycle("IL9012", "Honda", "CBR");

    ParkingSpace evSpace(102, true);
    ParkingSpace regularSpace(103, false);

    cout << "--- Testing EV Reserved Space ---" << endl;

    cout << "Car entering EV space: "
         << (evSpace.parkVehicle(&car) ? "Accepted" : "Rejected")
         << endl;

    cout << "Motorcycle entering EV space: "
         << (evSpace.parkVehicle(&motorcycle) ? "Accepted" : "Rejected")
         << endl;

    cout << "Electric vehicle entering EV space: "
         << (evSpace.parkVehicle(&electricCar) ? "Accepted" : "Rejected")
         << endl;

    cout << "\n--- Testing Regular Space ---" << endl;

    cout << "Car entering regular space: "
         << (regularSpace.parkVehicle(&car) ? "Accepted" : "Rejected")
         << endl;

    return 0;
}

