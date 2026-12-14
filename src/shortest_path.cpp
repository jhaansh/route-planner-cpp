#include "shortest_path.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include "min_heap.hpp"

// Dijkstra when useHeuristic is false, A* when it is true.
static Result search(const Graph& g, int src, int dst, bool useHeuristic) {
    const double INF = std::numeric_limits<double>::infinity();
    std::vector<double> dist(g.size(), INF);
    std::vector<int> parent(g.size(), -1);
    std::vector<bool> done(g.size(), false);
    MinHeap heap;
    Result res;

    dist.at(src) = 0;
    heap.push({0, src});

    while (!heap.empty()) {
        int u = heap.pop().node;
        if (done[u]) continue;  // outdated entry
        done[u] = true;
        res.visited++;
        if (u == dst) break;

        for (const Edge& e : g.neighbors(u)) {
            double nd = dist[u] + e.km;
            if (nd < dist[e.to]) {
                dist[e.to] = nd;
                parent[e.to] = u;
                double h = useHeuristic ? haversineKm(g.node(e.to), g.node(dst)) : 0;
                heap.push({nd + h, e.to});
            }
        }
    }

    if (dist.at(dst) == INF) return res;  // no route
    res.km = dist[dst];
    for (int v = dst; v != -1; v = parent[v]) res.path.push_back(v);
    std::reverse(res.path.begin(), res.path.end());
    return res;
}

Result dijkstra(const Graph& g, int src, int dst) {
    return search(g, src, dst, false);
}

Result aStar(const Graph& g, int src, int dst) {
    return search(g, src, dst, true);
}

// Searches forward from src and backward from dst until the two can't do better.
Result bidirectionalDijkstra(const Graph& g, int src, int dst) {
    const double INF = std::numeric_limits<double>::infinity();
    // Index 0 is the forward search, index 1 is the backward search.
    std::vector<double> dist[2] = {std::vector<double>(g.size(), INF),
                                   std::vector<double>(g.size(), INF)};
    std::vector<int> parent[2] = {std::vector<int>(g.size(), -1), std::vector<int>(g.size(), -1)};
    std::vector<bool> done[2] = {std::vector<bool>(g.size(), false),
                                 std::vector<bool>(g.size(), false)};
    MinHeap heap[2];
    double reached[2] = {0, 0};  // distance of the latest node finalised on each side
    double best = INF;           // shortest complete route found so far
    int meet = -1;               // node where that route's two halves join
    Result res;

    dist[0].at(src) = 0;
    dist[1].at(dst) = 0;
    heap[0].push({0, src});
    heap[1].push({0, dst});
    if (src == dst) { best = 0; meet = src; }

    int side = 0;
    while (!heap[0].empty() && !heap[1].empty() && reached[0] + reached[1] < best) {
        int u = heap[side].pop().node;
        if (!done[side][u]) {
            done[side][u] = true;
            reached[side] = dist[side][u];
            res.visited++;

            const std::vector<Edge>& edges = side == 0 ? g.neighbors(u) : g.incoming(u);
            for (const Edge& e : edges) {
                double nd = dist[side][u] + e.km;
                if (nd < dist[side][e.to]) {
                    dist[side][e.to] = nd;
                    parent[side][e.to] = u;
                    heap[side].push({nd, e.to});
                }
                if (nd + dist[1 - side][e.to] < best) {  // the two searches touch here
                    best = dist[side][e.to] + dist[1 - side][e.to];
                    meet = e.to;
                }
            }
        }
        side = 1 - side;  // take turns
    }

    if (meet == -1) return res;  // no route
    res.km = best;
    for (int v = meet; v != -1; v = parent[0][v]) res.path.push_back(v);
    std::reverse(res.path.begin(), res.path.end());
    for (int v = parent[1][meet]; v != -1; v = parent[1][v]) res.path.push_back(v);
    return res;
}