#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Donor.h"
#include <vector>
#include <list>

class HashTable {
private:
    static const int TABLE_SIZE = 100;
    std::vector<std::list<Donor>> table;

    int hashFunction(int key) const;

public:
    HashTable();

    void insert(const Donor& donor);
    Donor* search(int id);
    bool remove(int id);
    void displayAll() const;
    int getSize() const;
};

#endif