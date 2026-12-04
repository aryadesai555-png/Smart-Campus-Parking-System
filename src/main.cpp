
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

#include <iostream>
#include <string>
#include <limits>
#include "ParkingSystem.h"

using namespace std;

int readInt(const string& prompt) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt) {
    double value;

    while (true) {
        cout << prompt;

        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

void vehicleMenu(ParkingSystem& system) {
    int choice;

    do {
        cout << "\n--- VEHICLE MANAGEMENT ---\n";
        cout << "1. Add vehicle\n";
        cout << "2. Search vehicle\n";
        cout << "0. Back\n";

        choice = readInt("Choice: ");

        if (choice == 1) {
            string plate = readText("Plate number: ");
            string make = readText("Make: ");
            string model = readText("Model: ");
            string type = readText("Type (Car/Motorcycle/EV): ");

            system.addVehicle(type, plate, make, model);
        }
        else if (choice == 2) {
            string plate = readText("Enter plate number: ");
            system.searchVehicle(plate);
        }
        else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void permitMenu(ParkingSystem& system) {
    int choice;

    do {
        cout << "\n--- PERMIT MANAGEMENT ---\n";
        cout << "1. Add permit\n";
        cout << "2. Search permit\n";
        cout << "3. Validate permit\n";
        cout << "0. Back\n";

        choice = readInt("Choice: ");

        if (choice == 1) {
            string id = readText("Permit ID: ");
            string plate = readText("Vehicle plate: ");
            string expiry = readText("Expiration date (YYYY-MM-DD): ");
            string type = readText("Permit type (Student/Faculty/Visitor): ");

            system.addPermit(id, plate, expiry, type);
        }
        else if (choice == 2) {
            string id = readText("Enter permit ID: ");
            system.searchPermit(id);
        }
        else if (choice == 3) {
            string plate = readText("Enter vehicle plate: ");
            system.validatePermit(plate);
        }
        else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void parkingMenu(ParkingSystem& system) {
    int choice;

    do {
        cout << "\n--- PARKING LOT MANAGEMENT ---\n";
        cout << "1. Create parking lot\n";
        cout << "2. Add parking space\n";
        cout << "3. Park vehicle\n";
        cout << "4. Remove vehicle from space\n";
        cout << "5. Display parking lots\n";
        cout << "0. Back\n";

        choice = readInt("Choice: ");

        if (choice == 1) {
            int id = readInt("Lot ID: ");
            string name = readText("Lot name: ");
            system.addLot(id, name);
        }
        else if (choice == 2) {
            int lotID = readInt("Lot ID: ");
            int spaceID = readInt("Space ID: ");
            int ev = readInt("EV reserved? (1 = Yes, 0 = No): ");

            system.addParkingSpace(lotID, spaceID, ev == 1);
        }
        else if (choice == 3) {
            int lotID = readInt("Lot ID: ");
            int spaceID = readInt("Space ID: ");
            string plate = readText("Vehicle plate: ");

            system.parkVehicle(lotID, spaceID, plate);
        }
        else if (choice == 4) {
            int lotID = readInt("Lot ID: ");
            int spaceID = readInt("Space ID: ");

            system.removeVehicleFromSpace(lotID, spaceID);
        }
        else if (choice == 5) {
            system.displayLots();
        }
        else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void waitlistMenu(ParkingSystem& system) {
    int choice;

    do {
        cout << "\n--- WAITLIST MANAGEMENT ---\n";
        cout << "1. Add vehicle to waitlist\n";
        cout << "2. View waitlist\n";
        cout << "3. Promote next vehicle\n";
        cout << "0. Back\n";

        choice = readInt("Choice: ");

        if (choice == 1) {
            string plate = readText("Vehicle plate: ");
            system.addToWaitlist(plate);
        }
        else if (choice == 2) {
            system.viewWaitlist();
        }
        else if (choice == 3) {
            int lotID = readInt("Lot ID: ");
            int spaceID = readInt("Space ID: ");

            system.promoteWaitlist(lotID, spaceID);
        }
        else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void violationMenu(ParkingSystem& system) {
    int choice;

    do {
        cout << "\n--- VIOLATION MANAGEMENT ---\n";
        cout << "1. Record violation\n";
        cout << "2. Display violations\n";
        cout << "0. Back\n";

        choice = readInt("Choice: ");

        if (choice == 1) {
            int id = readInt("Violation ID: ");
            string plate = readText("Vehicle plate: ");
            string description = readText("Description: ");
            double fine = readDouble("Fine amount: ");
            string date = readText("Date (YYYY-MM-DD): ");

            system.addViolation(id, plate, description, fine, date);
        }
        else if (choice == 2) {
            system.displayViolations();
        }
        else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void reportsMenu(ParkingSystem& system) {
    int choice;

    do {
        cout << "\n--- REPORTS ---\n";
        cout << "1. Parking occupancy report\n";
        cout << "2. Display parking lots\n";
        cout << "0. Back\n";

        choice = readInt("Choice: ");

        if (choice == 1) {
            system.displayOccupancy();
        }
        else if (choice == 2) {
            system.displayLots();
        }
        else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void persistenceMenu(ParkingSystem& system) {
    int choice;

    do {
        cout << "\n--- DATA PERSISTENCE ---\n";
        cout << "1. Save data\n";
        cout << "2. Load data\n";
        cout << "3. Back up data\n";
        cout << "0. Back\n";

        choice = readInt("Choice: ");

        if (choice == 1) {
            system.saveData();
        }
        else if (choice == 2) {
            system.loadData();
        }
        else if (choice == 3) {
            system.backupData();
        }
        else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void performanceMenu(ParkingSystem& system) {
    cout << "\n--- PERFORMANCE TESTING ---\n";
    system.runPerformanceDemo();
}

int main() {
    ParkingSystem system;

    system.loadData();

    int choice;

    cout << "========================================\n";
    cout << "  SMART CAMPUS PARKING SYSTEM\n";
    cout << "========================================\n";

    do {
        cout << "\n=============== MAIN MENU ===============\n";
        cout << "1. Vehicle Management\n";
        cout << "2. Permit Management\n";
        cout << "3. Parking Lot Management\n";
        cout << "4. Waitlist Management\n";
        cout << "5. Violation Management\n";
        cout << "6. Reports\n";
        cout << "7. Data Persistence\n";
        cout << "8. Performance Testing\n";
        cout << "9. Generate Demo Data\n";
        cout << "0. Save and Exit\n";
        cout << "=========================================\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                vehicleMenu(system);
                break;

            case 2:
                permitMenu(system);
                break;

            case 3:
                parkingMenu(system);
                break;

            case 4:
                waitlistMenu(system);
                break;

            case 5:
                violationMenu(system);
                break;

            case 6:
                reportsMenu(system);
                break;

            case 7:
                persistenceMenu(system);
                break;

            case 8:
                performanceMenu(system);
                break;

            case 9:
                system.generateDemoData();
                break;

            case 0:
                system.saveData();
                cout << "\nThank you for using Smart Campus Parking System!\n";
                break;

            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}

