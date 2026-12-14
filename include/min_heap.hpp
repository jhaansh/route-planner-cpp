#pragma once
#include <cstddef>
#include <vector>

struct HeapItem { double priority; int node; };

class MinHeap {
public:
    void push(HeapItem item);
    HeapItem pop();  // removes and returns the smallest priority
    bool empty() const { return data_.empty(); }
private:
    std::vector<HeapItem> data_;
};
