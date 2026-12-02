#include <gtest/gtest.h>

#include <cstddef>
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
