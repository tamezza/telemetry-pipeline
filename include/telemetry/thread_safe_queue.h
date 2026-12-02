#pragma once

#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <optional>
#include <utility>

#include "telemetry/ring_buffer.h"

namespace telemetry {

// Bounded FIFO queue that several threads can use at the same time.
template <typename T>
class ThreadSafeQueue {
public:
    explicit ThreadSafeQueue(std::size_t capacity) : buffer_(capacity) {}

    // Returns false if the queue is full or closed.
    bool try_push(T item) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (closed_ || !buffer_.push(std::move(item))) {
                return false;
            }
        }
        not_empty_.notify_one();
        return true;
    }

    // Waits until an item is available. Returns std::nullopt only when
    // the queue has been closed and is empty.
    std::optional<T> wait_pop() {
        std::unique_lock<std::mutex> lock(mutex_);
        not_empty_.wait(lock, [this] { return !buffer_.empty() || closed_; });
        return buffer_.pop();
    }

    // No more items will be accepted. Wakes every waiting consumer.
    void close() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            closed_ = true;
        }
        not_empty_.notify_all();
    }

    std::size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.size();
    }

private:
    mutable std::mutex mutex_;
    std::condition_variable not_empty_;
    RingBuffer<T> buffer_;
    bool closed_ = false;
};

}  // namespace telemetry
