
#ifndef VEHICLE_H
#define VEHICLE_H

#include <iostream>
#include <string>
using namespace std;

class Vehicle {
private:
    string plateNumber;
    string make;
    string model;

public:
    // Default constructor
    Vehicle()
        : plateNumber(""), make(""), model("") {}

    // Parameterized constructor
    Vehicle(string plate, string vehicleMake, string vehicleModel)
        : plateNumber(plate),
          make(vehicleMake),
          model(vehicleModel) {}

    // Virtual destructor
    virtual ~Vehicle() = default;

    // Getters
    string getPlateNumber() const {
        return plateNumber;
    }

    string getMake() const {
        return make;
    }

    string getModel() const {
        return model;
    }

    // Setters
    void setPlateNumber(string plate) {
        plateNumber = plate;
    }

    void setMake(string vehicleMake) {
        make = vehicleMake;
    }

    void setModel(string vehicleModel) {
        model = vehicleModel;
    }

    // Virtual functions
    virtual string getVehicleType() const {
        return "Vehicle";
    }

    virtual bool requiresEVSpace() const {
        return false;
    }

    virtual void displayInfo() const {
        cout << "Plate Number: " << plateNumber << endl;
        cout << "Make: " << make << endl;
        cout << "Model: " << model << endl;
        cout << "Vehicle Type: " << getVehicleType() << endl;
    }
};

// Car class
class Car : public Vehicle {
public:
    Car(string plate, string make, string model)
        : Vehicle(plate, make, model) {}

    string getVehicleType() const override {
        return "Car";
    }
};

// Motorcycle class
class Motorcycle : public Vehicle {
public:
    Motorcycle(string plate, string make, string model)
        : Vehicle(plate, make, model) {}

    string getVehicleType() const override {
        return "Motorcycle";
    }
};

// Electric Vehicle class
class EV : public Vehicle {
public:
    EV(string plate, string make, string model)
        : Vehicle(plate, make, model) {}

    string getVehicleType() const override {
        return "Electric Vehicle";
    }

    bool requiresEVSpace() const override {
        return true;
    }
};

#endif

