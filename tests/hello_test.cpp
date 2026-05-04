#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>
#include <iostream>
#include <stdexcept>
#include <cassert>
#include "../src/hello.hpp"
using namespace std;

// ─────────────────────────────────────────────
//  Simple test harness (no external framework)
// ─────────────────────────────────────────────
int tests_run    = 0;
int tests_passed = 0;

#define TEST(name) void name()
#define RUN(name)  do { \
    cout << "  Running " #name " ... "; \
    try { name(); cout << "✅ PASS" << endl; tests_passed++; } \
    catch (const exception& e) { cout << "❌ FAIL: " << e.what() << endl; } \
    tests_run++; \
} while(0)

#define ASSERT_EQ(a, b) if ((a) != (b)) throw runtime_error( \
    "Expected " + to_string(b) + " but got " + to_string(a))
#define ASSERT_TRUE(expr) if (!(expr)) throw runtime_error("Assertion failed: " #expr)

// ─────────────────────────────────────────────
//  Tests
// ─────────────────────────────────────────────

TEST(test_initial_size_is_zero) {
    QueueTees<Cutie*> q(5);
    ASSERT_EQ(q.size(), 0);
    ASSERT_TRUE(q.is_empty());
}

TEST(test_enqueue_increases_size) {
    Puppy p;
    QueueTees<Cutie*> q(5);
    q.enqueue(&p);
    ASSERT_EQ(q.size(), 1);
}

TEST(test_dequeue_returns_fifo_order) {
    Puppy puppy;
    Kitty kitty;
    PygmyMarmoset marmoset;

    QueueTees<Cutie*> q(5);
    q.enqueue(&puppy);
    q.enqueue(&kitty);
    q.enqueue(&marmoset);

    ASSERT_TRUE(q.dequeue() == &puppy);
    ASSERT_TRUE(q.dequeue() == &kitty);
    ASSERT_TRUE(q.dequeue() == &marmoset);
}

TEST(test_dequeue_decreases_size) {
    Puppy p;
    Kitty k;
    QueueTees<Cutie*> q(5);
    q.enqueue(&p);
    q.enqueue(&k);
    q.dequeue();
    ASSERT_EQ(q.size(), 1);
}

TEST(test_enqueue_on_full_queue_leaves_queue_unchanged) {
    Puppy p1, p2, p3, p4;
    QueueTees<Cutie*> q(3);
    q.enqueue(&p1);
    q.enqueue(&p2);
    q.enqueue(&p3);
    q.enqueue(&p4);          // should be silently rejected
    ASSERT_EQ(q.size(), 3);
    ASSERT_TRUE(q.is_full());
}

TEST(test_dequeue_on_empty_queue_throws) {
    QueueTees<Cutie*> q(3);
    bool threw = false;
    try {
        q.dequeue();
    } catch (const underflow_error&) {
        threw = true;
    }
    ASSERT_TRUE(threw);
}

TEST(test_clear_resets_size_to_zero) {
    Puppy p;
    Kitty k;
    QueueTees<Cutie*> q(5);
    q.enqueue(&p);
    q.enqueue(&k);
    q.clear();
    ASSERT_EQ(q.size(), 0);
    ASSERT_TRUE(q.is_empty());
}

TEST(test_generic_int_queue) {
    QueueTees<int> q(3);
    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);
    ASSERT_EQ(q.size(), 3);
    ASSERT_EQ(q.dequeue(), 1);
    ASSERT_EQ(q.dequeue(), 2);
    ASSERT_EQ(q.dequeue(), 3);
    ASSERT_EQ(q.size(), 0);
}

TEST(test_reuse_after_clear) {
    Puppy p;
    QueueTees<Cutie*> q(2);
    q.enqueue(&p);
    q.clear();
    q.enqueue(&p);   // should work fine after clear
    ASSERT_EQ(q.size(), 1);
}

// ─────────────────────────────────────────────
//  Main
// ─────────────────────────────────────────────
int main() {
    cout << "\n🐾 QueueTees Test Suite\n" << endl;

    RUN(test_initial_size_is_zero);
    RUN(test_enqueue_increases_size);
    RUN(test_dequeue_returns_fifo_order);
    RUN(test_dequeue_decreases_size);
    RUN(test_enqueue_on_full_queue_leaves_queue_unchanged);
    RUN(test_dequeue_on_empty_queue_throws);
    RUN(test_clear_resets_size_to_zero);
    RUN(test_generic_int_queue);
    RUN(test_reuse_after_clear);

    cout << "\nResults: " << tests_passed << " / " << tests_run << " passed." << endl;
    return (tests_passed == tests_run) ? 0 : 1;
}