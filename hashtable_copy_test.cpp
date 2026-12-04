#include <iostream>
#include "include/HashTable.h"
using namespace std;

int main() {
    HashTable<string, int> original;

    original.insert("A", 100);
    original.insert("B", 200);

    // Test copy constructor
    HashTable<string, int> copied(original);

    // Test copy assignment operator
    HashTable<string, int> assigned;
    assigned = original;

    // Modify original
    original.insert("C", 300);

    int value = 0;

    cout << "Original size: " << original.size() << endl;
    cout << "Copied size: " << copied.size() << endl;
    cout << "Assigned size: " << assigned.size() << endl;

    cout << "Copied contains C: "
         << copied.search("C", value) << endl;

    cout << "Assigned contains C: "
         << assigned.search("C", value) << endl;

    return 0;
}
