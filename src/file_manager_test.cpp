#include <iostream>
#include <vector>
#include <string>
#include "FileManager.h"

using namespace std;

int main() {
    FileManager manager;

    vector<string> vehicleRecords = {
        "plateNumber,make,model,type",
        "CAR123,Toyota,Camry,Car",
        "EV456,Tesla,Model3,EV",
        "BIKE789,Honda,CB500,Motorcycle"
    };

    cout << "--- Testing Save ---" << endl;

    manager.saveRecords("vehicles.csv", vehicleRecords);

    cout << "\n--- Testing File Exists ---" << endl;

    if (manager.fileExists("vehicles.csv")) {
        cout << "Vehicle file exists." << endl;
    } else {
        cout << "Vehicle file not found." << endl;
    }

    cout << "\n--- Testing Load ---" << endl;

    vector<string> loadedRecords;

    if (manager.loadRecords("vehicles.csv", loadedRecords)) {
        for (const string& record : loadedRecords) {
            cout << record << endl;
        }
    }

    cout << "\n--- Testing Backup ---" << endl;

    manager.backupFile("vehicles.csv");

    cout << "\n--- Testing File Status ---" << endl;

    manager.displayFileStatus("vehicles.csv");
    manager.displayFileStatus("permits.csv");

    return 0;
}
