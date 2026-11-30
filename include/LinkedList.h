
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
    LinkedList() : head(nullptr), count(0) {}

    // Deep copy constructor
    LinkedList(const LinkedList& other)
        : head(nullptr), count(0) {
        Node* current = other.head;

        while (current != nullptr) {
            add(current->data);
            current = current->next;
        }
    }

    // Deep copy assignment operator
    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            clear();

            Node* current = other.head;

            while (current != nullptr) {
                add(current->data);
                current = current->next;
            }
        }

        return *this;
    }

    // Destructor
    ~LinkedList() {
        clear();
    }

    // Add an item to the end
    void add(const T& value) {
        Node* newNode = new Node(value);

        if (head == nullptr) {
            head = newNode;
        } else {
            Node* current = head;

            while (current->next != nullptr) {
                current = current->next;
            }

            current->next = newNode;
        }

        count++;
    }

    // Find an item using a condition
    template <typename Predicate>
    T* findIf(Predicate condition) {
        Node* current = head;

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
        const Node* current = head;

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
        if (head == nullptr) {
            return false;
        }

        Node* temp = head;
        head = head->next;

        delete temp;
        count--;

        return true;
    }

    // Remove the first item matching a condition
    template <typename Predicate>
    bool removeIf(Predicate condition) {
        Node* current = head;
        Node* previous = nullptr;

        while (current != nullptr) {
            if (condition(current->data)) {
                if (previous == nullptr) {
                    head = current->next;
                } else {
                    previous->next = current->next;
                }

                delete current;
                count--;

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
        const Node* current = head;

        while (current != nullptr) {
            items.push_back(current->data);
            current = current->next;
        }

        return items;
    }

    // Display all items
    void display() const {
        const Node* current = head;

        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }

        cout << endl;
    }

    // Return number of items
    int size() const {
        return count;
    }

    // Check whether list is empty
    bool isEmpty() const {
        return head == nullptr;
    }

    // Remove all items
    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }

        count = 0;
    }
};

#endif

