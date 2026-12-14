#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include "graph.hpp"
#include "osm.hpp"
#include "shortest_path.hpp"

using Clock = std::chrono::steady_clock;

struct Stats {
    double ms = 0;
    long long visited = 0;
};

// Runs one algorithm and adds its time and visited nodes to s.
template <typename F>
static Result timed(F f, Stats& s) {
    auto t0 = Clock::now();
    Result r = f();
    s.ms += std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
    s.visited += r.visited;
    return r;
}

static void row(const std::string& name, const Stats& s, const Stats& base, int n) {
    double avgMs = s.ms / n, avgVisited = static_cast<double>(s.visited) / n;
    double saved = 100.0 * (1.0 - static_cast<double>(s.visited) / base.visited);
    std::cout << std::left << std::setw(16) << name << std::right << std::fixed
              << std::setw(12) << std::setprecision(3) << avgMs
              << std::setw(16) << std::setprecision(1) << avgVisited
              << std::setw(14) << saved << "%\n";
}

// Usage: benchmark <map.osm> [routes, default 200]
int main(int argc, char* argv[]) {
    try {
        if (argc < 2) {
            std::cout << "Usage: benchmark map.osm [routes]\n";
            return 1;
        }
        int wanted = argc > 2 ? std::stoi(argv[2]) : 200;
        Graph g = loadOsm(argv[1]);
        std::cout << "Loaded " << g.size() << " road points\n";

        std::mt19937 rng(42);  // fixed seed, so every run uses the same routes
        std::uniform_int_distribution<int> pick(0, g.size() - 1);

        Stats d, a, b;
        int done = 0, mismatches = 0;
        for (int tries = 0; done < wanted && tries < wanted * 50; ++tries) {
            int src = pick(rng), dst = pick(rng);
            if (src == dst) continue;

            Stats td, ta, tb;
            Result rd = timed([&] { return dijkstra(g, src, dst); }, td);
            if (rd.path.empty()) continue;  // no route between these two points
            Result ra = timed([&] { return aStar(g, src, dst); }, ta);
            Result rb = timed([&] { return bidirectionalDijkstra(g, src, dst); }, tb);

            if (std::fabs(rd.km - ra.km) > 1e-6 || std::fabs(rd.km - rb.km) > 1e-6) ++mismatches;
            d.ms += td.ms; d.visited += td.visited;
            a.ms += ta.ms; a.visited += ta.visited;
            b.ms += tb.ms; b.visited += tb.visited;
            ++done;
        }
        if (done == 0) throw std::runtime_error("no routes found");

        std::cout << "\nRoutes tested: " << done << "   Distance mismatches: " << mismatches << "\n\n";
        std::cout << std::left << std::setw(16) << "Algorithm" << std::right
                  << std::setw(12) << "Avg ms" << std::setw(16) << "Avg visited"
                  << std::setw(15) << "Fewer nodes\n";
        row("Dijkstra", d, d, done);
        row("A*", a, d, done);
        row("Bidirectional", b, d, done);
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
}