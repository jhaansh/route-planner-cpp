#include "min_heap.hpp"
#include <stdexcept>
#include <utility>

void MinHeap::push(HeapItem item) {
    data_.push_back(item);
    std::size_t i = data_.size() - 1;
    while (i > 0) {  // sift up
        std::size_t parent = (i - 1) / 2;
        if (data_[parent].priority <= data_[i].priority) break;
        std::swap(data_[parent], data_[i]);
        i = parent;
    }
}

HeapItem MinHeap::pop() {
    if (data_.empty()) throw std::out_of_range("pop from empty heap");
    HeapItem top = data_[0];
    data_[0] = data_.back();
    data_.pop_back();
    std::size_t i = 0, n = data_.size();
    while (true) {  // sift down
        std::size_t left = 2 * i + 1, right = left + 1, smallest = i;
        if (left < n && data_[left].priority < data_[smallest].priority) smallest = left;
        if (right < n && data_[right].priority < data_[smallest].priority) smallest = right;
        if (smallest == i) break;
        std::swap(data_[i], data_[smallest]);
        i = smallest;
    }
    return top;
}