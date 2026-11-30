
#include <iostream>
#include "Queue.h"
using namespace std;

int main() {
    Queue<string> original;

    original.enqueue("Vehicle A");
    original.enqueue("Vehicle B");
    original.enqueue("Vehicle C");

    cout << "--- Original Queue ---" << endl;
    original.display();

    // Test copy constructor
    Queue<string> copied(original);

    cout << "\n--- Copied Queue ---" << endl;
    copied.display();

    // Modify the copied queue
    copied.dequeue();
    copied.enqueue("Vehicle D");

    cout << "\n--- Original After Copy Modification ---" << endl;
    original.display();

    cout << "\n--- Modified Copy ---" << endl;
    copied.display();

    // Test assignment operator
    Queue<string> assigned;
    assigned = original;

    cout << "\n--- Assigned Queue ---" << endl;
    assigned.display();

    cout << "\nOriginal size: " << original.size() << endl;
    cout << "Copied size: " << copied.size() << endl;
    cout << "Assigned size: " << assigned.size() << endl;

    return 0;
}

