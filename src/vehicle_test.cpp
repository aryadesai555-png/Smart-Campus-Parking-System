#include <iostream>
#include "Vehicle.h"
using namespace std;

int main() {

    Vehicle* vehicles[3];

    vehicles[0] = new Car("IL1234", "Toyota", "Camry");
    vehicles[1] = new Motorcycle("IL5678", "Honda", "CBR");
    vehicles[2] = new EV("IL9012", "Tesla", "Model 3");

    for (int i = 0; i < 3; i++) {
        cout << "\n--- Vehicle " << i + 1 << " ---\n";
        vehicles[i]->displayInfo();
    }

    for (int i = 0; i < 3; i++) {
        delete vehicles[i];
    }

    return 0;
}

