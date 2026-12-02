#include <gtest/gtest.h>
#include <optional>
#include <utility>

#include "telemetry/ring_buffer.h"

using telemetry::RingBuffer;

TEST(RingBuffer, StartsEmpty) {
    RingBuffer<int> buf(3);

    EXPECT_TRUE(buf.empty());
    EXPECT_EQ(buf.size(), 0u);
    EXPECT_EQ(buf.pop(), std::nullopt);
}

TEST(RingBuffer, PopReturnsItemsInPushOrder) {
    RingBuffer<int> buf(3);
    buf.push(10);
    buf.push(20);

    EXPECT_EQ(buf.pop(), 10);
    EXPECT_EQ(buf.pop(), 20);
}

// capacity 2: two pushes return true, the third returns false, size stays 2
TEST(RingBuffer, PushFailsWhenFull) {
    RingBuffer<int> buf(2);

    EXPECT_TRUE(buf.push(1));
    EXPECT_TRUE(buf.push(2));
    EXPECT_FALSE(buf.push(3));   // no room left: rejected

    EXPECT_TRUE(buf.full());
    EXPECT_EQ(buf.size(), 2u);
}

// capacity 2: push 1, push 2, pop, push 3, then pop twice and expect 2 then 3
TEST(RingBuffer, WrapsAround) {
    RingBuffer<int> buf(2);
    buf.push(1);
    buf.push(2);                 // slots: [1, 2], full

    EXPECT_EQ(buf.pop(), 1);     // frees slot 0
    EXPECT_TRUE(buf.push(3));    // tail wraps around: 3 goes into slot 0

    EXPECT_EQ(buf.pop(), 2);     // still in arrival order
    EXPECT_EQ(buf.pop(), 3);
    EXPECT_TRUE(buf.empty());
}

TEST(RingBuffer, MovedFromBufferIsEmpty) {
    RingBuffer<int> a(2);
    a.push(1);

    RingBuffer<int> b = std::move(a);

    EXPECT_EQ(b.pop(), 1);        // b received the content
    EXPECT_TRUE(a.empty());       // a should have nothing left
    EXPECT_EQ(a.pop(), std::nullopt);   // safe to call, returns nothing
    EXPECT_FALSE(a.push(5));            // capacity is now 0, push refused
}


