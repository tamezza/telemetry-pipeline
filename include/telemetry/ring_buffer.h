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

    // One owner only: copying is forbidden.
    RingBuffer(const RingBuffer&) = delete;
    RingBuffer& operator=(const RingBuffer&) = delete;

    // Moving transfers the storage and leaves the source empty.
    RingBuffer(RingBuffer&& other) noexcept
        : data_(std::move(other.data_)),
          capacity_(std::exchange(other.capacity_, 0)),
          head_(std::exchange(other.head_, 0)),
          tail_(std::exchange(other.tail_, 0)),
          size_(std::exchange(other.size_, 0)) {}

    RingBuffer& operator=(RingBuffer&& other) noexcept {
        if (this != &other) {
            data_ = std::move(other.data_);
            capacity_ = std::exchange(other.capacity_, 0);
            head_ = std::exchange(other.head_, 0);
            tail_ = std::exchange(other.tail_, 0);
            size_ = std::exchange(other.size_, 0);
        }
        return *this;
    }

    ~RingBuffer() = default;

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
