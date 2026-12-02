#pragma once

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

    // Returns false if the queue is full.
    bool try_push(T item) {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.push(std::move(item));
    }

    // Returns std::nullopt if the queue is empty.
    std::optional<T> try_pop() {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.pop();
    }

    std::size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return buffer_.size();
    }

private:
    mutable std::mutex mutex_;
    RingBuffer<T> buffer_;
};

}  // namespace telemetry
