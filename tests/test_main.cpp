#include <cmath>
#include <exception>
#include <iostream>
#include "io.hpp"
#include "kd_tree.hpp"
#include "min_heap.hpp"

static int failed = 0;
template <class F> void test(const char* name, F f) {
    try {
        bool ok = f();
        std::cout << (ok ? "PASS " : "FAIL ") << name << "\n";
        if (!ok) ++failed;
    } catch (const std::exception& e) {
        std::cout << "TODO " << name << " (" << e.what() << ")\n";
        ++failed;
    }
}

int main() {
    Graph g = loadGraph("data/nodes.csv", "data/edges.csv");
    int last = g.size() - 1;
    test("heap order", [] {
        MinHeap h;
        for (int x : {5, 1, 4, 2, 3}) h.push({double(x), x});
        for (int x = 1; x <= 5; ++x) if (h.pop().node != x) return false;
        return h.empty();
    });
    test("dijkstra finds a route", [&] {
        Result r = dijkstra(g, 0, last);
        return !r.path.empty() && r.path.front() == 0 && r.path.back() == last;
    });
    test("a* matches dijkstra", [&] {
        return std::fabs(aStar(g, 0, last).km - dijkstra(g, 0, last).km) < 1e-9;
    });
    test("k-d tree nearest", [&] {
        KdTree t(g);
        for (int i = 0; i < g.size(); ++i)
            if (t.nearest(g.node(i).lat, g.node(i).lon) != i) return false;
        return true;
    });
    test("bidirectional matches dijkstra", [&] {
        return std::fabs(bidirectionalDijkstra(g, 0, last).km - dijkstra(g, 0, last).km) < 1e-9;
    });
    return failed ? 1 : 0;
}
