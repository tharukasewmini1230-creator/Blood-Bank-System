#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include "Donor.h"
#include <vector>

using namespace std;

struct DonorNode {
    Donor donor;
    double priority;

    DonorNode(Donor d, double p) : donor(d), priority(p) {}
};

class PriorityQueue {
private:
    vector<DonorNode> heap;

    // ADD THESE (IMPORTANT FIX)
    int parent(int i);
    int leftChild(int i);
    int rightChild(int i);

    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    PriorityQueue();

    void push(const Donor& donor, double priority);
    Donor pop();
    Donor peek() const;

    bool isEmpty() const;
    int size() const;

    void display() const;
};

#endif