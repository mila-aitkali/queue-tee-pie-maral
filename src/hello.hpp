#pragma once
#include <stdexcept>
#include <iostream>
#include "cutie.hpp"

// ─────────────────────────────────────────────
//  QueueTees — Generic FIFO Queue
//
//  Template parameter T lets callers specify what
//  type the queue holds. Defaults to Cutie*.
//
//  Uses a fixed-size circular buffer internally.
//  Add-ons included:
//    ✅ (1 Credit)  clear() method
//    ✅ (3 Credits) Generic type via class template
// ─────────────────────────────────────────────
template <typename T = Cutie*>
class QueueTees {
private:
    static const int DEFAULT_CAPACITY = 10;

    T*  data;       // heap-allocated array of T
    int capacity;   // maximum number of elements
    int front;      // index of the front element
    int back;       // index one past the last element
    int count;      // current number of elements

public:
    explicit QueueTees(int capacity = DEFAULT_CAPACITY);
    ~QueueTees();

    void enqueue(T item);
    T    dequeue();
    int  size()     const;
    bool is_empty() const;
    bool is_full()  const;
    void clear();
};

// ── Template definitions must live in the header ──
#include "hello.cpp"