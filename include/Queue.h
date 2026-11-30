
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;

        Node(const T& value)
            : data(value), next(nullptr) {}
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    // Default constructor
    Queue()
        : frontNode(nullptr), rearNode(nullptr), count(0) {}

    // Deep copy constructor
    Queue(const Queue& other)
        : frontNode(nullptr), rearNode(nullptr), count(0) {
        Node* current = other.frontNode;

        while (current != nullptr) {
            enqueue(current->data);
            current = current->next;
        }
    }

    // Deep copy assignment operator
    Queue& operator=(const Queue& other) {
        if (this != &other) {
            clear();

            Node* current = other.frontNode;

            while (current != nullptr) {
                enqueue(current->data);
                current = current->next;
            }
        }

        return *this;
    }

    // Destructor
    ~Queue() {
        clear();
    }

    // Check whether queue is empty
    bool isEmpty() const {
        return frontNode == nullptr;
    }

    // Return queue size
    int size() const {
        return count;
    }

    // Add an item to the rear
    void enqueue(const T& value) {
        Node* newNode = new Node(value);

        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }

        count++;
    }

    // Remove the front item
    bool dequeue() {
        if (isEmpty()) {
            return false;
        }

        Node* temp = frontNode;
        frontNode = frontNode->next;

        if (frontNode == nullptr) {
            rearNode = nullptr;
        }

        delete temp;
        count--;

        return true;
    }

    // View the front item
    T peek() const {
        if (isEmpty()) {
            throw runtime_error("Queue is empty!");
        }

        return frontNode->data;
    }

    // Display all items
    void display() const {
        const Node* current = frontNode;

        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }

        cout << endl;
    }

    // Remove all items
    void clear() {
        while (frontNode != nullptr) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }

        rearNode = nullptr;
        count = 0;
    }
};

#endif

