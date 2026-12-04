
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

#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <vector>

using namespace std;

template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next;

        Node(const T& value)
            : data(value), next(nullptr) {}
    };

    Node* head;
    int count;

public:
    // Default constructor
    LinkedList()
        : head(nullptr), count(0) {}

    // Deep copy constructor
    LinkedList(const LinkedList& other)
        : head(nullptr), count(0) {

        try {
            Node* current = other.head;

            while (current != nullptr) {
                this->add(current->data);
                current = current->next;
            }
        }
        catch (...) {
            this->clear();
            throw;
        }
    }

    // Deep copy assignment operator
    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            LinkedList temp(other);

            Node* oldHead = this->head;
            int oldCount = this->count;

            this->head = temp.head;
            this->count = temp.count;

            temp.head = oldHead;
            temp.count = oldCount;
        }

        return *this;
    }

    // Destructor
    ~LinkedList() {
        this->clear();
    }

    // Add an item to the end
    void add(const T& value) {
        Node* newNode = new Node(value);

        if (this->head == nullptr) {
            this->head = newNode;
        }
        else {
            Node* current = this->head;

            while (current->next != nullptr) {
                current = current->next;
            }

            current->next = newNode;
        }

        this->count++;
    }

    // Find an item using a condition
    template <typename Predicate>
    T* findIf(Predicate condition) {
        Node* current = this->head;

        while (current != nullptr) {
            if (condition(current->data)) {
                return &current->data;
            }

            current = current->next;
        }

        return nullptr;
    }

    // Const version of findIf
    template <typename Predicate>
    const T* findIf(Predicate condition) const {
        const Node* current = this->head;

        while (current != nullptr) {
            if (condition(current->data)) {
                return &current->data;
            }

            current = current->next;
        }

        return nullptr;
    }

    // Remove the first item
    bool removeFirst() {
        if (this->head == nullptr) {
            return false;
        }

        Node* temp = this->head;
        this->head = this->head->next;

        delete temp;
        this->count--;

        return true;
    }

    // Remove the first item matching a condition
    template <typename Predicate>
    bool removeIf(Predicate condition) {
        Node* current = this->head;
        Node* previous = nullptr;

        while (current != nullptr) {
            if (condition(current->data)) {
                if (previous == nullptr) {
                    this->head = current->next;
                }
                else {
                    previous->next = current->next;
                }

                delete current;
                this->count--;

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    // Return a copy of all items in the list
    vector<T> getAll() const {
        vector<T> items;
        const Node* current = this->head;

        while (current != nullptr) {
            items.push_back(current->data);
            current = current->next;
        }

        return items;
    }

    // Display all items
    void display() const {
        const Node* current = this->head;

        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }

        cout << endl;
    }

    // Return number of items
    int size() const {
        return this->count;
    }

    // Check whether list is empty
    bool isEmpty() const {
        return this->head == nullptr;
    }

    // Remove all items
    void clear() {
        while (this->head != nullptr) {
            Node* temp = this->head;
            this->head = this->head->next;
            delete temp;
        }

        this->count = 0;
    }
};

#endif

