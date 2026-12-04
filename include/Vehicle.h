/*
Name : Arya Desai
Subject : Data Structures with Data Science II
Semester : Fall 2026
Description : This project implements a Smart Campus Parking and Permit Management System using C++. It manages vehicles, parking permits,
	      parking lots, parking spaces, violations, and waitlists. It also demonstrates object-oriented programming,
	      inheritance, polymorphism, templates, and data structures. 
References: 1. ChatGPT - Assistance with debugging
	    2. Stack Overflow - Troubleshooting references
	    3. Course Lecture Notes - Concepts and implementation guidance covered during lectures.
*/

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
    Vehicle() {
        this->plateNumber = "";
        this->make = "";
        this->model = "";
    }

    // Parameterized constructor
    Vehicle(string plateNumber, string make, string model) {
        this->plateNumber = plateNumber;
        this->make = make;
        this->model = model;
    }

    // Virtual destructor
    virtual ~Vehicle() = default;

    // Getters
    string getPlateNumber() const {
        return this->plateNumber;
    }

    string getMake() const {
        return this->make;
    }

    string getModel() const {
        return this->model;
    }

    // Setters
    void setPlateNumber(string plateNumber) {
        this->plateNumber = plateNumber;
    }

    void setMake(string make) {
        this->make = make;
    }

    void setModel(string model) {
        this->model = model;
    }

    // Virtual functions
    virtual string getVehicleType() const {
        return "Vehicle";
    }

    virtual bool requiresEVSpace() const {
        return false;
    }

    virtual void displayInfo() const {
        cout << "Plate Number: " << this->plateNumber << endl;
        cout << "Make: " << this->make << endl;
        cout << "Model: " << this->model << endl;
        cout << "Vehicle Type: " << this->getVehicleType() << endl;
    }
};

// Car class
class Car : public Vehicle {
public:
    Car(string plateNumber, string make, string model)
        : Vehicle(plateNumber, make, model) {}

    string getVehicleType() const override {
        return "Car";
    }
};

// Motorcycle class
class Motorcycle : public Vehicle {
public:
    Motorcycle(string plateNumber, string make, string model)
        : Vehicle(plateNumber, make, model) {}

    string getVehicleType() const override {
        return "Motorcycle";
    }
};

// Electric Vehicle class
class EV : public Vehicle {
public:
    EV(string plateNumber, string make, string model)
        : Vehicle(plateNumber, make, model) {}

    string getVehicleType() const override {
        return "Electric Vehicle";
    }

    bool requiresEVSpace() const override {
        return true;
    }
};

#endif

