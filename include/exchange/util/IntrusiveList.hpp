#pragma once

#include <cstddef>
#include <iterator>

namespace exchange::util {

template <typename T>
struct IntrusiveNode {
    T* prev{nullptr};
    T* next{nullptr};
};

template <typename T, IntrusiveNode<T> T::* NodeMember>
class IntrusiveList {
public:
    IntrusiveList() = default;

    void push_back(T* element) {
        auto& node = element->*NodeMember;
        node.next = nullptr;
        node.prev = tail_;

        if (tail_) {
            (tail_->*NodeMember).next = element;
        } else {
            head_ = element;
        }
        tail_ = element;
        ++size_;
    }

    void remove(T* element) {
        auto& node = element->*NodeMember;

        if (node.prev) {
            (node.prev->*NodeMember).next = node.next;
        } else {
            head_ = node.next;
        }

        if (node.next) {
            (node.next->*NodeMember).prev = node.prev;
        } else {
            tail_ = node.prev;
        }

        node.prev = nullptr;
        node.next = nullptr;
        --size_;
    }

    [[nodiscard]] T* front() const { return head_; }
    [[nodiscard]] bool empty() const { return head_ == nullptr; }
    [[nodiscard]] std::size_t size() const { return size_; }

private:
    T* head_{nullptr};
    T* tail_{nullptr};
    std::size_t size_{0};
};

} // namespace exchange::util
