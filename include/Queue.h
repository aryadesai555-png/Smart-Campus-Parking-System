
/*
Name : Arya Desai

Subject : Data Structures with Data Science II

Semester : Fall 2026

Description :
This project implements a Smart Campus Parking and Permit Management
System using C++. It manages vehicles, parking permits, parking lots,
parking spaces, violations, and waitlists. It also demonstrates
object-oriented programming, inheritance, polymorphism, templates,
and data structures.

References:
1. ChatGPT - Assistance with debugging
2. Stack Overflow - Troubleshooting references
3. Course Lecture Notes - Concepts and implementation guidance
   covered during lectures.
*/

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

        try {
            Node* current = other.frontNode;

            while (current != nullptr) {
                this->enqueue(current->data);
                current = current->next;
            }
        }
        catch (...) {
            this->clear();
            throw;
        }
    }

    // Deep copy assignment operator
    Queue& operator=(const Queue& other) {
        if (this != &other) {
            Queue temp(other);

            Node* oldFront = this->frontNode;
            Node* oldRear = this->rearNode;
            int oldCount = this->count;

            this->frontNode = temp.frontNode;
            this->rearNode = temp.rearNode;
            this->count = temp.count;

            temp.frontNode = oldFront;
            temp.rearNode = oldRear;
            temp.count = oldCount;
        }

        return *this;
    }

    // Destructor
    ~Queue() {
        this->clear();
    }

    // Check whether queue is empty
    bool isEmpty() const {
        return this->frontNode == nullptr;
    }

    // Return queue size
    int size() const {
        return this->count;
    }

    // Add an item to the rear
    void enqueue(const T& value) {
        Node* newNode = new Node(value);

        if (this->isEmpty()) {
            this->frontNode = this->rearNode = newNode;
        }
        else {
            this->rearNode->next = newNode;
            this->rearNode = newNode;
        }

        this->count++;
    }

    // Remove the front item
    bool dequeue() {
        if (this->isEmpty()) {
            return false;
        }

        Node* temp = this->frontNode;
        this->frontNode = this->frontNode->next;

        if (this->frontNode == nullptr) {
            this->rearNode = nullptr;
        }

        delete temp;
        this->count--;

        return true;
    }

    // View the front item
    T peek() const {
        if (this->isEmpty()) {
            throw runtime_error("Queue is empty!");
        }

        return this->frontNode->data;
    }

    // Display all items
    void display() const {
        const Node* current = this->frontNode;

        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }

        cout << endl;
    }

    // Remove all items
    void clear() {
        while (this->frontNode != nullptr) {
            Node* temp = this->frontNode;
            this->frontNode = this->frontNode->next;
            delete temp;
        }

        this->rearNode = nullptr;
        this->count = 0;
    }
};

#endif

