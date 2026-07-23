#pragma once

#include <atomic>
#include <cstddef>
#include <memory>
#include <type_traits>

#include <new>

constexpr std::size_t CACHE_LINE_SIZE = 64;

namespace exchange::util {

template <typename T, std::size_t Capacity>
class SPSCQueue {
    static_assert((Capacity & (Capacity - 1)) == 0, "Capacity must be a power of 2 for fast modulo");

public:
    // Using raw alignment instead of vector/unique_ptr to completely skip default constructor requirements
    SPSCQueue() : buffer_(reinterpret_cast<T*>(::operator new(Capacity * sizeof(T), std::align_val_t{CACHE_LINE_SIZE}))) {}

    ~SPSCQueue() {
        ::operator delete(buffer_, std::align_val_t{CACHE_LINE_SIZE});
    }

    // Delete copy and move
    SPSCQueue(const SPSCQueue&) = delete;
    SPSCQueue& operator=(const SPSCQueue&) = delete;

    [[nodiscard]] bool push(const T& item) noexcept {
        const std::size_t current_tail = tail_.load(std::memory_order_relaxed);
        const std::size_t next_tail = (current_tail + 1) & (Capacity - 1);

        if (next_tail == head_.load(std::memory_order_acquire)) {
            return false; // Queue is full
        }

        // Placement new for trivially copyable/assignable types or custom assignment
        buffer_[current_tail] = item;
        tail_.store(next_tail, std::memory_order_release);
        return true;
    }

    [[nodiscard]] bool pop(T& item) noexcept {
        const std::size_t current_head = head_.load(std::memory_order_relaxed);

        if (current_head == tail_.load(std::memory_order_acquire)) {
            return false; // Queue is empty
        }

        item = buffer_[current_head];
        head_.store((current_head + 1) & (Capacity - 1), std::memory_order_release);
        return true;
    }

private:
    alignas(CACHE_LINE_SIZE) std::atomic<std::size_t> head_{0};
    alignas(CACHE_LINE_SIZE) std::atomic<std::size_t> tail_{0};
    
    // Aligned to cache line to prevent false sharing with metadata
    alignas(CACHE_LINE_SIZE) T* buffer_;
};

} // namespace exchange::util
