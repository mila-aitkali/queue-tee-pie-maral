#include <iostream>
#include "src/hello.hpp"
using namespace std;

int main() {
    // ── Create cute objects ──────────────────
    Puppy         puppy;
    Kitty         kitty;
    PygmyMarmoset marmoset;

    // ── Create a queue (max 3 cuties) ────────
    QueueTees<Cutie*> queue(3);

    // Size should be 0
    cout << "Initial size: " << queue.size() << endl;  // → 0

    // ── Enqueue all three ────────────────────
    queue.enqueue(&puppy);
    queue.enqueue(&kitty);
    queue.enqueue(&marmoset);

    cout << "Size after 3 enqueues: " << queue.size() << endl; // → 3

    // ── Try to enqueue onto a full queue ─────
    Puppy extra_puppy;
    queue.enqueue(&extra_puppy);   // → "Queue is full!" message

    // ── Dequeue in FIFO order ────────────────
    Cutie* first = queue.dequeue();
    cout << "Dequeued: " << first->get_description()
         << " (cuteness: " << first->get_cuteness_rating() << ")" << endl;

    Cutie* second = queue.dequeue();
    cout << "Dequeued: " << second->get_description()
         << " (cuteness: " << second->get_cuteness_rating() << ")" << endl;

    Cutie* third = queue.dequeue();
    cout << "Dequeued: " << third->get_description()
         << " (cuteness: " << third->get_cuteness_rating() << ")" << endl;

    cout << "Size after 3 dequeues: " << queue.size() << endl; // → 0

    // ── Demonstrate clear() ──────────────────
    queue.enqueue(&puppy);
    queue.enqueue(&kitty);
    cout << "Size before clear: " << queue.size() << endl; // → 2
    queue.clear();
    cout << "Size after clear:  " << queue.size() << endl; // → 0

    // ── Demonstrate generic template ─────────
    // A queue of plain ints — same class, different type
    QueueTees<int> int_queue(5);
    int_queue.enqueue(42);
    int_queue.enqueue(7);
    cout << "\nGeneric int queue size: " << int_queue.size() << endl; // → 2
    cout << "Dequeued int: " << int_queue.dequeue() << endl;          // → 42

    return 0;
}