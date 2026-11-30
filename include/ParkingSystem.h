
#ifndef PARKINGSYSTEM_H
#define PARKINGSYSTEM_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>

#include "Vehicle.h"
#include "Permit.h"
#include "ParkingLot.h"
#include "ParkingSpace.h"
#include "Violation.h"
#include "HashTable.h"
#include "Queue.h"
#include "LinkedList.h"
#include "FileManager.h"
#include "PerformanceMonitor.h"

using namespace std;

class ParkingSystem {
private:
    vector<unique_ptr<Vehicle>> vehicles;
    vector<unique_ptr<Permit>> permits;
    vector<ParkingLot> lots;

    HashTable<string, Vehicle*> vehicleIndex;
    HashTable<string, Permit*> permitIndex;

    Queue<string> waitlist;
    LinkedList<Violation> violations;

    FileManager fileManager;
    PerformanceMonitor performanceMonitor;

    ParkingLot* findLot(int lotID) {
        for (ParkingLot& lot : lots) {
            if (lot.getLotID() == lotID) {
                return &lot;
            }
        }
        return nullptr;
    }

    string currentDate() const {
        auto now = chrono::system_clock::now();
        time_t timeNow = chrono::system_clock::to_time_t(now);

        tm* localTime = localtime(&timeNow);

        if (localTime == nullptr) {
            return "";
        }

        ostringstream date;
        date << put_time(localTime, "%Y-%m-%d");
        return date.str();
    }

public:
    ParkingSystem() = default;

    // Add a vehicle using runtime polymorphism
    bool addVehicle(const string& type,
                    const string& plate,
                    const string& make,
                    const string& model) {

        Vehicle* existing = nullptr;

        if (vehicleIndex.search(plate, existing)) {
            cout << "Error: Vehicle plate already exists." << endl;
            return false;
        }

        unique_ptr<Vehicle> vehicle;

        if (type == "Car") {
            vehicle = make_unique<Car>(plate, make, model);
        }
        else if (type == "Motorcycle") {
            vehicle = make_unique<Motorcycle>(plate, make, model);
        }
        else if (type == "EV") {
            vehicle = make_unique<EV>(plate, make, model);
        }
        else {
            cout << "Invalid vehicle type." << endl;
            return false;
        }

        Vehicle* vehiclePointer = vehicle.get();

        vehicles.push_back(std::move(vehicle));
        vehicleIndex.insert(plate, vehiclePointer);

        cout << "Vehicle added successfully." << endl;
        return true;
    }

    // Search for a vehicle by plate number
    bool searchVehicle(const string& plate) const {
        Vehicle* vehicle = nullptr;

        if (!vehicleIndex.search(plate, vehicle)) {
            cout << "Vehicle not found." << endl;
            return false;
        }

        vehicle->displayInfo();
        return true;
    }

    // Add a permit using runtime polymorphism
    bool addPermit(const string& type,
                   const string& id,
                   const string& plate,
                   const string& expiry) {

        Vehicle* vehicle = nullptr;

        if (!vehicleIndex.search(plate, vehicle)) {
            cout << "Error: Register the vehicle before assigning a permit."
                 << endl;
            return false;
        }

        Permit* existing = nullptr;

        if (permitIndex.search(id, existing)) {
            cout << "Error: Permit ID already exists." << endl;
            return false;
        }

        unique_ptr<Permit> permit;

        if (type == "Student") {
            permit = make_unique<StudentPermit>(id, plate, expiry);
        }
        else if (type == "Faculty") {
            permit = make_unique<FacultyPermit>(id, plate, expiry);
        }
        else if (type == "Visitor") {
            permit = make_unique<VisitorPermit>(id, plate, expiry);
        }
        else {
            cout << "Invalid permit type." << endl;
            return false;
        }

        Permit* permitPointer = permit.get();

        permits.push_back(std::move(permit));
        permitIndex.insert(id, permitPointer);

        cout << "Permit added successfully." << endl;
        return true;
    }

    // Search for a permit
    bool searchPermit(const string& id) const {
        Permit* permit = nullptr;

        if (!permitIndex.search(id, permit)) {
            cout << "Permit not found." << endl;
            return false;
        }

        permit->displayInfo();
        return true;
    }

    // Validate a vehicle's permit
    bool validatePermit(const string& plate) const {
        string today = currentDate();

        for (const auto& permit : permits) {
            if (permit->getPlateNumber() == plate &&
                permit->getExpirationDate() >= today) {

                cout << "Valid "
                     << permit->getPermitType()
                     << " found." << endl;
                return true;
            }
        }

        cout << "No valid permit found for this vehicle." << endl;
        return false;
    }

    // Create a parking lot
    bool addLot(int id, const string& name) {
        if (findLot(id) != nullptr) {
            cout << "Error: Lot ID already exists." << endl;
            return false;
        }

        lots.emplace_back(id, name);

        cout << "Parking lot created successfully." << endl;
        return true;
    }

    // Add a space to a parking lot
    bool addParkingSpace(int lotID, int spaceID, bool evReserved) {
        ParkingLot* lot = findLot(lotID);

        if (lot == nullptr) {
            cout << "Parking lot not found." << endl;
            return false;
        }

        return lot->addSpace(spaceID, evReserved);
    }

    // Park a vehicle
    bool parkVehicle(int lotID, int spaceID,
                     const string& plate) {

        Vehicle* vehicle = nullptr;

        if (!vehicleIndex.search(plate, vehicle)) {
            cout << "Vehicle not registered." << endl;
            return false;
        }

        if (!validatePermit(plate)) {
            return false;
        }

        ParkingLot* lot = findLot(lotID);

        if (lot == nullptr) {
            cout << "Parking lot not found." << endl;
            return false;
        }

        return lot->parkVehicle(spaceID, vehicle);
    }

    // Remove a parked vehicle
    bool removeVehicleFromSpace(int lotID, int spaceID) {
        ParkingLot* lot = findLot(lotID);

        if (lot == nullptr) {
            cout << "Parking lot not found." << endl;
            return false;
        }

        return lot->removeVehicle(spaceID);
    }

    // Add a vehicle to the waitlist
    void addToWaitlist(const string& plate) {
        Vehicle* vehicle = nullptr;

        if (!vehicleIndex.search(plate, vehicle)) {
            cout << "Vehicle is not registered." << endl;
            return;
        }

        waitlist.enqueue(plate);
        cout << "Vehicle added to the waitlist." << endl;
    }

    // View the next vehicle waiting
    void viewWaitlist() const {
        if (waitlist.isEmpty()) {
            cout << "Waitlist is empty." << endl;
            return;
        }

        cout << "Vehicles waiting: " << waitlist.size() << endl;
        cout << "Next vehicle: " << waitlist.peek() << endl;
        cout << "Waitlist: ";
        waitlist.display();
    }

    // Promote the next vehicle from the waitlist
    bool promoteWaitlist(int lotID, int spaceID) {
        if (waitlist.isEmpty()) {
            cout << "Waitlist is empty." << endl;
            return false;
        }

        string plate = waitlist.peek();

        if (!parkVehicle(lotID, spaceID, plate)) {
            cout << "Promotion unsuccessful. Vehicle remains in waitlist."
                 << endl;
            return false;
        }

        waitlist.dequeue();
        cout << plate << " promoted from the waitlist." << endl;
        return true;
    }

    // Record a violation
    void addViolation(int id,
                      const string& plate,
                      const string& description,
                      double fine,
                      const string& date) {

        if (fine < 0) {
            cout << "Fine cannot be negative." << endl;
            return;
        }

        violations.add(
            Violation(id, plate, description, fine, date)
        );

        cout << "Violation recorded successfully." << endl;
    }

    // Display violation records
    void displayViolations() const {
        if (violations.isEmpty()) {
            cout << "No violations recorded." << endl;
            return;
        }

        cout << "\nTotal violations: " << violations.size() << endl;
        violations.display();
    }

    // Display all parking lots
    void displayLots() const {
        if (lots.empty()) {
            cout << "No parking lots available." << endl;
            return;
        }

        for (const ParkingLot& lot : lots) {
            lot.displayOccupancyReport();
            lot.displayAllSpaces();
        }
    }

    // Display system occupancy
    void displayOccupancy() const {
        int total = 0;
        int occupied = 0;

        for (const ParkingLot& lot : lots) {
            total += lot.getTotalSpaces();
            occupied += lot.getOccupiedSpaces();
        }

        cout << "\n========== CAMPUS OCCUPANCY =========="
             << endl;
        cout << "Total Spaces: " << total << endl;
        cout << "Occupied Spaces: " << occupied << endl;
        cout << "Available Spaces: " << total - occupied << endl;

        double percentage = total == 0
            ? 0.0
            : (static_cast<double>(occupied) / total) * 100.0;

        cout << fixed << setprecision(2);
        cout << "Occupancy Rate: " << percentage << "%" << endl;
    }

    // Save application records
    bool saveData() {
        vector<string> vehicleRecords;
        vector<string> permitRecords;
        vector<string> violationRecords;

        vehicleRecords.push_back(
            "plate,make,model,type"
        );

        for (const auto& vehicle : vehicles) {
            vehicleRecords.push_back(
                vehicle->getPlateNumber() + "," +
                vehicle->getMake() + "," +
                vehicle->getModel() + "," +
                vehicle->getVehicleType()
            );
        }

        permitRecords.push_back(
            "id,plate,expiry,type"
        );

        for (const auto& permit : permits) {
            permitRecords.push_back(
                permit->getPermitID() + "," +
                permit->getPlateNumber() + "," +
                permit->getExpirationDate() + "," +
                permit->getPermitType()
            );
        }

        violationRecords.push_back(
            "id,plate,fine,date,description"
        );

        for (const Violation& violation : violations.getAll()) {
            violationRecords.push_back(
                to_string(violation.getViolationID()) + "," +
                violation.getPlateNumber() + "," +
                to_string(violation.getFineAmount()) + "," +
                violation.getViolationDate() + "," +
                violation.getDescription()
            );
        }

        vector<string> lotRecords;
        vector<string> spaceRecords;

        lotRecords.push_back("lot_id,lot_name");
        spaceRecords.push_back(
            "lot_id,space_id,ev_reserved,occupied,plate"
        );

        for (const ParkingLot& lot : lots) {
            lotRecords.push_back(
                to_string(lot.getLotID()) + "," + lot.getLotName()
            );

            for (const ParkingSpace& space : lot.getSpaces()) {
                Vehicle* parked = space.getParkedVehicle();

                spaceRecords.push_back(
                    to_string(lot.getLotID()) + "," +
                    to_string(space.getSpaceID()) + "," +
                    (space.getIsEVReserved() ? "1" : "0") + "," +
                    (space.getIsOccupied() ? "1" : "0") + "," +
                    (parked != nullptr ? parked->getPlateNumber() : "")
                );
            }
        }

        bool lotsSaved =
            fileManager.saveRecords("parking_lots.csv", lotRecords);

        bool spacesSaved =
            fileManager.saveRecords("parking_spaces.csv", spaceRecords);

        bool vehiclesSaved =
            fileManager.saveRecords("vehicles.csv", vehicleRecords);

        bool permitsSaved =
            fileManager.saveRecords("permits.csv", permitRecords);

        bool violationsSaved =
            fileManager.saveRecords("violations.csv", violationRecords);

        return vehiclesSaved && permitsSaved && violationsSaved &&
               lotsSaved && spacesSaved;
    }

    // Load vehicle and permit records
    bool loadData() {
        vector<string> records;
        bool success = true;

        if (fileManager.loadRecords("vehicles.csv", records)) {
            for (size_t i = 1; i < records.size(); i++) {
                string plate, make, model, type;
                stringstream line(records[i]);

                getline(line, plate, ',');
                getline(line, make, ',');
                getline(line, model, ',');
                getline(line, type, ',');

                if (type == "Electric Vehicle") type = "EV";
                addVehicle(type, plate, make, model);
            }
        } else {
            success = false;
        }

        if (fileManager.loadRecords("permits.csv", records)) {
            for (size_t i = 1; i < records.size(); i++) {
                string id, plate, expiry, type;
                stringstream line(records[i]);

                getline(line, id, ',');
                getline(line, plate, ',');
                getline(line, expiry, ',');
                getline(line, type, ',');

                if (type == "Student Permit") {
                    addPermit("Student", id, plate, expiry);
                }
                else if (type == "Faculty Permit") {
                    addPermit("Faculty", id, plate, expiry);
                }
                else if (type == "Visitor Permit") {
                    addPermit("Visitor", id, plate, expiry);
                }
            }
        } else {
            success = false;
        }

        if (fileManager.loadRecords("violations.csv", records)) {
            for (size_t i = 1; i < records.size(); i++) {
                stringstream line(records[i]);
                string idText, plate, fineText, date, description;

                getline(line, idText, ',');
                getline(line, plate, ',');
                getline(line, fineText, ',');
                getline(line, date, ',');
                getline(line, description);

                try {
                    int id = stoi(idText);
                    double fine = stod(fineText);

                    const Violation* existing = violations.findIf(
                        [id](const Violation& item) {
                            return item.getViolationID() == id;
                        }
                    );

                    if (existing == nullptr && fine >= 0) {
                        violations.add(
                            Violation(id, plate, description, fine, date)
                        );
                    }
                }
                catch (const exception&) {
                    cerr << "Skipping invalid violation record: "
                         << records[i] << endl;
                }
            }
        } else {
            success = false;
        }

        // Restore parking lots.
        if (fileManager.loadRecords("parking_lots.csv", records)) {
            for (size_t i = 1; i < records.size(); i++) {
                string idText, name;
                stringstream line(records[i]);

                getline(line, idText, ',');
                getline(line, name);

                try {
                    int id = stoi(idText);
                    if (findLot(id) == nullptr) {
                        addLot(id, name);
                    }
                } catch (const exception&) {
                    cerr << "Skipping invalid parking lot record: "
                         << records[i] << endl;
                }
            }
        } else {
            success = false;
        }

        // Restore parking spaces and reconnect parked vehicles.
        if (fileManager.loadRecords("parking_spaces.csv", records)) {
            for (size_t i = 1; i < records.size(); i++) {
                string lotText, spaceText, evText, occupiedText, plate;
                stringstream line(records[i]);

                getline(line, lotText, ',');
                getline(line, spaceText, ',');
                getline(line, evText, ',');
                getline(line, occupiedText, ',');
                getline(line, plate);

                try {
                    int lotID = stoi(lotText);
                    int spaceID = stoi(spaceText);
                    bool evReserved = (evText == "1");
                    bool occupied = (occupiedText == "1");

                    ParkingLot* lot = findLot(lotID);
                    if (lot == nullptr) {
                        cerr << "Skipping space: parking lot not found."
                             << endl;
                        continue;
                    }

                    if (lot->findSpace(spaceID) == nullptr) {
                        addParkingSpace(lotID, spaceID, evReserved);
                    }

                    if (occupied && !plate.empty()) {
                        ParkingSpace* space = lot->findSpace(spaceID);
                        if (space != nullptr && !space->getIsOccupied()) {
                            if (!parkVehicle(lotID, spaceID, plate)) {
                                cerr << "Could not restore vehicle "
                                     << plate << " to its parking space."
                                     << endl;
                            }
                        }
                    }
                } catch (const exception&) {
                    cerr << "Skipping invalid parking space record: "
                         << records[i] << endl;
                }
            }
        } else {
            success = false;
        }

        return success;
    }

    // Create backups
    void backupData() const {
        fileManager.backupFile("vehicles.csv");
        fileManager.backupFile("permits.csv");
        fileManager.backupFile("violations.csv");
        fileManager.backupFile("parking_lots.csv");
        fileManager.backupFile("parking_spaces.csv");
    }

    // Performance monitoring
    void runPerformanceDemo() {
        vector<int> sizes = {1000, 10000, 50000};

        performanceMonitor.clearResults();

        for (int n : sizes) {

            // 1. Insertion
            performanceMonitor.measure(
                "Insertion",
                n,
                [n]() {
                    vector<int> data;
                    data.reserve(n);

                    for (int i = 0; i < n; i++) {
                        data.push_back(i);
                    }
                }
            );

            // 2. Searching
            vector<int> searchData(n);
            for (int i = 0; i < n; i++) {
                searchData[i] = i;
            }

            performanceMonitor.measure(
                "Searching",
                n,
                [&searchData, n]() {
                    auto result = find(
                        searchData.begin(),
                        searchData.end(),
                        n - 1
                    );
                    (void)result;
                }
            );

            // 3. Deletion
            performanceMonitor.measure(
                "Deletion",
                n,
                [n]() {
                    vector<int> data(n);
                    for (int i = 0; i < n; i++) {
                        data[i] = i;
                    }

                    data.erase(
                        remove(data.begin(), data.end(), n / 2),
                        data.end()
                    );
                }
            );

            // 4. Sorting
            performanceMonitor.measure(
                "Sorting",
                n,
                [n]() {
                    vector<int> data(n);

                    for (int i = 0; i < n; i++) {
                        data[i] = n - i;
                    }

                    sort(data.begin(), data.end());
                }
            );
        }

        performanceMonitor.displayResults();
        performanceMonitor.saveResults();
    }

    // Generate demonstration records
    void generateDemoData() {
        addVehicle("Car", "CAR101", "Toyota", "Camry");
        addVehicle("EV", "EV202", "Tesla", "Model 3");
        addVehicle("Motorcycle", "MOTO303", "Honda", "CB500");

        addPermit("Student", "P101", "CAR101", "2027-12-31");
        addPermit("Faculty", "P202", "EV202", "2027-12-31");
        addPermit("Visitor", "P303", "MOTO303", "2027-12-31");

        addLot(1, "Main Campus Lot");
        addParkingSpace(1, 101, false);
        addParkingSpace(1, 102, true);
        addParkingSpace(1, 103, false);

        addViolation(
            1, "CAR101",
            "Parking in a restricted area",
            50.0, currentDate()
        );

        cout << "\nDemo data generation completed." << endl;
    }

    // Get system counts
    int getVehicleCount() const {
        return static_cast<int>(vehicles.size());
    }

    int getPermitCount() const {
        return static_cast<int>(permits.size());
    }

    int getLotCount() const {
        return static_cast<int>(lots.size());
    }

    int getViolationCount() const {
        return violations.size();
    }
};

#endif

