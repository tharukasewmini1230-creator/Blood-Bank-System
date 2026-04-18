#include "../include/HashTable.h"
#include <iostream>

HashTable::HashTable() {
    table.resize(TABLE_SIZE);
}

int HashTable::hashFunction(int key) const {
    return key % TABLE_SIZE;
}

void HashTable::insert(const Donor& donor) {
    int index = hashFunction(donor.getId());
    table[index].push_back(donor);
}

Donor* HashTable::search(int id) {
    int index = hashFunction(id);

    for (auto& donor : table[index]) {
        if (donor.getId() == id) {
            return &donor;
        }
    }
    return nullptr;
}

bool HashTable::remove(int id) {
    int index = hashFunction(id);

    for (auto it = table[index].begin(); it != table[index].end(); ++it) {
        if (it->getId() == id) {
            table[index].erase(it);
            return true;
        }
    }
    return false;
}

void HashTable::displayAll() const {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (!table[i].empty()) {
            std::cout << "Bucket " << i << ":\n";

            for (const auto& donor : table[i]) {
                donor.display();
                std::cout << "-------------------\n";
            }
        }
    }
}

int HashTable::getSize() const {
    int count = 0;

    for (const auto& bucket : table) {
        count += bucket.size();
    }

    return count;
}