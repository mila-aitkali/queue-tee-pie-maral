#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

// ── Constructor ──────────────────────────────
template <typename T>
QueueTees<T>::QueueTees(int capacity)
    : capacity(capacity), front(0), back(0), count(0)
{
    data = new T[capacity];
}

// ── Destructor ───────────────────────────────
template <typename T>
QueueTees<T>::~QueueTees() {
    delete[] data;
}

// ── enqueue ──────────────────────────────────
// Adds an element to the back of the queue.
// Prints a message and leaves the queue unchanged if full.
template <typename T>
void QueueTees<T>::enqueue(T item) {
    if (is_full()) {
        cout << "⚠️  Queue is full! Could not enqueue item." << endl;
        return;
    }
    data[back] = item;
    back = (back + 1) % capacity;  // wrap-around for circular behaviour
    count++;
}

// ── dequeue ──────────────────────────────────
// Removes and returns the front element.
// Throws underflow_error if the queue is empty.
template <typename T>
T QueueTees<T>::dequeue() {
    if (is_empty()) {
        throw underflow_error("Queue is empty — nothing to dequeue.");
    }
    T item = data[front];
    front = (front + 1) % capacity; // wrap-around
    count--;
    return item;
}

// ── size ─────────────────────────────────────
template <typename T>
int QueueTees<T>::size() const {
    return count;
}

// ── is_empty ─────────────────────────────────
template <typename T>
bool QueueTees<T>::is_empty() const {
    return count == 0;
}

// ── is_full ──────────────────────────────────
template <typename T>
bool QueueTees<T>::is_full() const {
    return count == capacity;
}

// ── clear (1-credit add-on) ───────────────────
// Resets indices so all slots are treated as empty.
// Does NOT delete pointed-to objects — caller retains ownership.
template <typename T>
void QueueTees<T>::clear() {
    front = 0;
    back  = 0;
    count = 0;
    cout << "🧹 Queue cleared." << endl;
}