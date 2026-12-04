#include <iostream>
#include "include/Violation.h"
using namespace std;

int main() {
    Violation original(101, "ABC123", "Illegal Parking", 100.0, "2026-12-02");

    // Test copy constructor
    Violation copied(original);

    // Test copy assignment
    Violation assigned;
    assigned = original;

    original.setFineAmount(200.0);

    cout << "Original fine: $" << original.getFineAmount() << endl;
    cout << "Copied fine: $" << copied.getFineAmount() << endl;
    cout << "Assigned fine: $" << assigned.getFineAmount() << endl;

    cout << "\nTesting operator>:" << endl;
    cout << (original > copied) << endl;

    cout << "\nTesting operator<<:" << endl;
    cout << copied << endl;

    return 0;
}

