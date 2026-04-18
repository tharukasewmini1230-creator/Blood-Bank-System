#include "../include/PriorityQueue.h"
#include <iostream>
#include <algorithm>

using namespace std;

// Constructor
PriorityQueue::PriorityQueue() {}

// Helper functions
int PriorityQueue::parent(int i) {
    return (i - 1) / 2;
}

int PriorityQueue::leftChild(int i) {
    return 2 * i + 1;
}

int PriorityQueue::rightChild(int i) {
    return 2 * i + 2;
}

// Heapify Up
void PriorityQueue::heapifyUp(int index) {
    while (index > 0 &&
           heap[parent(index)].priority < heap[index].priority) {
        swap(heap[parent(index)], heap[index]);
        index = parent(index);
    }
}

// Heapify Down
void PriorityQueue::heapifyDown(int index) {
    int largest = index;
    int left = leftChild(index);
    int right = rightChild(index);

    if (left < heap.size() &&
        heap[left].priority > heap[largest].priority) {
        largest = left;
    }

    if (right < heap.size() &&
        heap[right].priority > heap[largest].priority) {
        largest = right;
    }

    if (largest != index) {
        swap(heap[index], heap[largest]);
        heapifyDown(largest);
    }
}

// Push
void PriorityQueue::push(const Donor& donor, double priority) {
    heap.push_back(DonorNode(donor, priority));
    heapifyUp(heap.size() - 1);
}

// Pop
Donor PriorityQueue::pop() {
    if (heap.empty()) {
        cout << "Priority Queue is empty!" << endl;
        return Donor(); // requires default constructor
    }

    Donor result = heap[0].donor;

    heap[0] = heap.back();
    heap.pop_back();

    if (!heap.empty()) {
        heapifyDown(0);
    }

    return result;
}

// Peek
Donor PriorityQueue::peek() const {
    if (heap.empty()) {
        cout << "Priority Queue is empty!" << endl;
        return Donor();
    }
    return heap[0].donor;
}

// Check empty
bool PriorityQueue::isEmpty() const {
    return heap.empty();
}

// Size
int PriorityQueue::size() const {
    return heap.size();
}

// Display
void PriorityQueue::display() const {
    cout << "\nPriority Queue:\n";

    for (const auto& node : heap) {
        cout << "Priority: " << node.priority << endl;
        node.donor.display();
        cout << "----------------------\n";
    }
}