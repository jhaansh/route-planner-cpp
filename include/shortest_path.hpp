#pragma once
#include <vector>
#include "graph.hpp"

struct Result {
    std::vector<int> path;  // empty if there is no route
    double km = 0;
    int visited = 0;        // nodes finalised, used for benchmarks
};

Result dijkstra(const Graph& g, int src, int dst);
Result aStar(const Graph& g, int src, int dst);
Result bidirectionalDijkstra(const Graph& g, int src, int dst);
