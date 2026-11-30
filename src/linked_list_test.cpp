#include <iostream>
#include "LinkedList.h"
using namespace std;

int main() {

    LinkedList<string> violations;

    cout << "Adding parking violations...\n";

    violations.add("V101 - No valid parking permit");
    violations.add("V102 - Parked in EV reserved space");
    violations.add("V103 - Parked in an unauthorized area");

    cout << "\nAll Parking Violations:\n";
    violations.display();

    cout << "\nTotal Violations: " << violations.size() << endl;

    cout << "\nRemoving first violation...\n";
    violations.removeFirst();

    cout << "\nUpdated Violations:\n";
    violations.display();

    cout << "\nRemaining Violations: " << violations.size() << endl;

    return 0;
}
