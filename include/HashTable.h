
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

    int hashFunction(const Key& key) const {
        return static_cast<int>(
            hash<Key>{}(key) % TABLE_SIZE
        );
    }

public:
    HashTable()
        : buckets(new LinkedList<Entry>[TABLE_SIZE]), count(0) {}

    ~HashTable() {
        delete[] buckets;
    }

    void insert(const Key& key, const Value& value) {
        int index = hashFunction(key);

        Entry* existing = buckets[index].findIf(
            [&key](const Entry& entry) {
                return entry.key == key;
            }
        );

        if (existing != nullptr) {
            existing->value = value;
            return;
        }

        buckets[index].add(Entry(key, value));
        count++;
    }

    bool search(const Key& key, Value& result) const {
        int index = hashFunction(key);

        const Entry* entry = buckets[index].findIf(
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

bool remove(const Key& key) {
    int index = hashFunction(key);

    bool removed = buckets[index].removeIf(
        [&key](const Entry& entry) {
            return entry.key == key;
        }
    );

    if (removed) {
        count--;
    }

    return removed;
}
    int size() const {
        return count;
    }

    void display() const {
        cout << "Hash Table entries: " << count << endl;
    }
};

#endif

