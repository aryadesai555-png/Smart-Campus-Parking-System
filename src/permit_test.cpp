#include <iostream>
#include "Permit.h"
using namespace std;

int main() {

    StudentPermit student("P101", "IL1234", "2027-12-31");
    FacultyPermit faculty("P102", "IL5678", "2027-12-31");
    VisitorPermit visitor("P103", "IL9012", "2026-12-31");

    cout << "\n--- Student Permit ---\n";
    student.displayInfo();

    cout << "\n--- Faculty Permit ---\n";
    faculty.displayInfo();

    cout << "\n--- Visitor Permit ---\n";
    visitor.displayInfo();

    return 0;
}
