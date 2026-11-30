#include <iostream>
#include "HashTable.h"
using namespace std;

int main() {
    HashTable<string, string> vehicles;

    vehicles.insert("IL1234", "Toyota Camry");
    vehicles.insert("IL5678", "Honda CBR");
    vehicles.insert("IL9012", "Tesla Model 3");

    string result;

    cout << "--- Before Deletion ---" << endl;
    cout << "Total entries: " << vehicles.size() << endl;

    if (vehicles.remove("IL1234"))
        cout << "IL1234 removed successfully." << endl;
    else
        cout << "Vehicle not found." << endl;

    cout << "\n--- After Deletion ---" << endl;
    cout << "Total entries: " << vehicles.size() << endl;

    if (vehicles.search("IL1234", result))
        cout << "Found: " << result << endl;
    else
        cout << "IL1234 not found." << endl;

    return 0;
}
