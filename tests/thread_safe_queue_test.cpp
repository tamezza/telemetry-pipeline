#include <gtest/gtest.h>

#include <chrono>
#include <cstddef>
#include <optional>
#include <thread>
#include <vector>

#include "telemetry/thread_safe_queue.h"

using telemetry::ThreadSafeQueue;

TEST(ThreadSafeQueue, ConcurrentPushesAreAllCounted) {
    const int kThreads = 4;
    const int kPerThread = 100000;
    ThreadSafeQueue<int> queue(kThreads * kPerThread);  

    std::vector<std::thread> threads;
    for (int t = 0; t < kThreads; ++t) {
        threads.emplace_back([&] {
            for (int i = 0; i < kPerThread; ++i) {
                queue.try_push(i);
            }
        });
    }
    for (auto& th : threads) {
        th.join();
    }

    EXPECT_EQ(queue.size(), static_cast<std::size_t>(kThreads * kPerThread));
}

TEST(ThreadSafeQueue, CloseWakesWaitingConsumer) {
    ThreadSafeQueue<int> queue(4);
    std::optional<int> received = 99;            // sentinel: must be overwritten

    std::thread consumer([&] { received = queue.wait_pop(); });

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    queue.close();                               // wakes the consumer
    consumer.join();

    EXPECT_EQ(received, std::nullopt);
}

TEST(ThreadSafeQueue, WaitPopBlocksUntilItemArrives) {
    ThreadSafeQueue<int> queue(4);
    std::optional<int> received;

    std::thread consumer([&] { received = queue.wait_pop(); });

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    queue.try_push(42);          // wakes the consumer
    consumer.join();

    EXPECT_EQ(received, 42);
}

TEST(ThreadSafeQueue, ProducerConsumerDeliversEverythingInOrder) {
    const int kItems = 10000;
    ThreadSafeQueue<int> queue(8);               // tiny on purpose: it fills up often
    std::vector<int> received;

    std::thread consumer([&] {
        while (auto item = queue.wait_pop()) {   // stops when closed and empty
            received.push_back(*item);
        }
    });

    for (int i = 0; i < kItems; ++i) {
        while (!queue.try_push(i)) {
            std::this_thread::yield();           // full: let the consumer run
        }
    }
    queue.close();
    consumer.join();

    ASSERT_EQ(received.size(), static_cast<std::size_t>(kItems));
    for (int i = 0; i < kItems; ++i) {
        EXPECT_EQ(received[i], i);
    }
}
