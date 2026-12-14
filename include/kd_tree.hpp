#pragma once
#include <vector>
#include "graph.hpp"

class KdTree {
public:
    explicit KdTree(const Graph& g);
    int nearest(double lat, double lon) const;  // node id
private:
    const Graph& g_;
    std::vector<int> ids_;  // node ids, arranged as a tree by your build step
};
