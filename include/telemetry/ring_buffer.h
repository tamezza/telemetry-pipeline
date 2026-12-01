#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <utility>

namespace telemetry {

// Fixed-capacity FIFO queue. T is the type of the stored elements.
template <typename T>
class RingBuffer {
public:
    explicit RingBuffer(std::size_t capacity)
        : data_(std::make_unique<T[]>(capacity)), capacity_(capacity) {}

    bool push(T item) {
        if (full()) {
            return false;
        }
        data_[tail_] = std::move(item);
        tail_ = (tail_ + 1) % capacity_;
        ++size_;
        return true;
    }

    std::optional<T> pop() {
        if (empty()) {
            return std::nullopt;
        }
        T item = std::move(data_[head_]);
        head_ = (head_ + 1) % capacity_;
        --size_;
        return item;
}

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }
    bool full() const { return size_ == capacity_; }

private:
    std::unique_ptr<T[]> data_;
    std::size_t capacity_;
    std::size_t head_ = 0;
    std::size_t tail_ = 0;
    std::size_t size_ = 0;
};

}  // namespace telemetry
