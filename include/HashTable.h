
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

#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <string>
#include <functional>

#include "LinkedList.h"

using namespace std;

template <typename Key, typename Value>
class HashTable {
private:
    struct Entry {
        Key key;
        Value value;

        Entry(const Key& k, const Value& v)
            : key(k), value(v) {}
    };

    static const int TABLE_SIZE = 10;

    LinkedList<Entry>* buckets;
    int count;

    // Generate a hash index for a key
    int hashFunction(const Key& key) const {
        return static_cast<int>(
            hash<Key>{}(key) % TABLE_SIZE
        );
    }

public:
    // Default constructor
    HashTable()
        : buckets(new LinkedList<Entry>[TABLE_SIZE]),
          count(0) {}

    // Deep copy constructor
    HashTable(const HashTable& other)
        : buckets(new LinkedList<Entry>[TABLE_SIZE]),
          count(other.count) {

        for (int i = 0; i < TABLE_SIZE; i++) {
            this->buckets[i] = other.buckets[i];
        }
    }

    // Deep copy assignment operator
    HashTable& operator=(const HashTable& other) {
        if (this != &other) {
            LinkedList<Entry>* newBuckets =
                new LinkedList<Entry>[TABLE_SIZE];

            try {
                for (int i = 0; i < TABLE_SIZE; i++) {
                    newBuckets[i] = other.buckets[i];
                }
            }
            catch (...) {
                delete[] newBuckets;
                throw;
            }

            delete[] this->buckets;

            this->buckets = newBuckets;
            this->count = other.count;
        }

        return *this;
    }

    // Destructor
    ~HashTable() {
        delete[] this->buckets;
    }

    // Insert or update an entry
    void insert(const Key& key, const Value& value) {
        int index = this->hashFunction(key);

        Entry* existing = this->buckets[index].findIf(
            [&key](const Entry& entry) {
                return entry.key == key;
            }
        );

        if (existing != nullptr) {
            existing->value = value;
            return;
        }

        this->buckets[index].add(Entry(key, value));
        this->count++;
    }

    // Search for an entry
    bool search(const Key& key, Value& result) const {
        int index = this->hashFunction(key);

        const Entry* entry = this->buckets[index].findIf(
            [&key](const Entry& item) {
                return item.key == key;
            }
        );

        if (entry == nullptr) {
            return false;
        }

        result = entry->value;
        return true;
    }

    // Remove an entry
    bool remove(const Key& key) {
        int index = this->hashFunction(key);

        bool removed = this->buckets[index].removeIf(
            [&key](const Entry& entry) {
                return entry.key == key;
            }
        );

        if (removed) {
            this->count--;
        }

        return removed;
    }

    // Return the number of entries
    int size() const {
        return this->count;
    }

    // Display hash table information
    void display() const {
        cout << "Hash Table entries: "
             << this->count << endl;
    }
};

#endif

