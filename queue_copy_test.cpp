#include <iostream>
#include "include/Queue.h"
using namespace std;

int main() {
    Queue<int> original;
    original.enqueue(10);
    original.enqueue(20);

    Queue<int> copied(original);

    Queue<int> assigned;
    assigned.enqueue(99);
    assigned = original;

    original.enqueue(30);

    cout << "Original size: " << original.size() << endl;
    cout << "Copied size: " << copied.size() << endl;
    cout << "Assigned size: " << assigned.size() << endl;

    cout << "Copied front: " << copied.peek() << endl;
    cout << "Assigned front: " << assigned.peek() << endl;

    cout << "Copied queue: ";
    copied.display();

    cout << "Assigned queue: ";
    assigned.display();

    return 0;
}
