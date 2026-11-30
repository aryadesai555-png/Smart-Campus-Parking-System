#include <iostream>
#include "Violation.h"

using namespace std;

int main() {
    Violation violation1(
        1,
        "CAR123",
        "Parking in a restricted area",
        75.00,
        "2026-11-24"
    );

    Violation violation2(
        2,
        "EV456",
        "Expired parking permit",
        50.00,
        "2026-11-24"
    );

    cout << "--- Violation 1 ---" << endl;
    violation1.displayInfo();

    cout << "\n--- Violation 2 ---" << endl;
    violation2.displayInfo();

    cout << "\n--- Testing Operator Overloading ---" << endl;

    if (violation1 > violation2) {
        cout << "Violation 1 has a higher fine." << endl;
    } else {
        cout << "Violation 2 has a higher or equal fine." << endl;
    }

    cout << "\n--- Testing Setter ---" << endl;

    violation2.setFineAmount(100.00);
    cout << "Updated fine: $" << violation2.getFineAmount() << endl;

    return 0;
}
