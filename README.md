# Route Planner in C++

A road route planner written from scratch in C++17. It loads real OpenStreetMap data, snaps any coordinate to the nearest road point, and finds the shortest route with three algorithms that are compared against each other.

![Route on a real map](docs/route.png)

## What I built myself

- Graph stored as adjacency lists, with a reverse adjacency list for backward search
- Binary min-heap (priority queue), without using `std::priority_queue`
- Dijkstra, A* (haversine heuristic) and bidirectional Dijkstra
- k-d tree that finds the nearest road point to any latitude and longitude
- OpenStreetMap loader that handles one-way roads and roundabouts
- Benchmark program that compares the algorithms on random routes

## Benchmark results

Tested on 200 random routes over a real map of Hazaribagh (1,635 road points). Every algorithm returned the same distance on all 200 routes.

| Algorithm | Avg time (ms) | Avg nodes visited | Fewer nodes than Dijkstra |
|---|---|---|---|
| Dijkstra | 0.034 | 816.9 | 0% |
| A* | 0.157 | 241.9 | 70.4% |
| Bidirectional | 0.164 | 533.0 | 34.8% |

A* and bidirectional Dijkstra visit far fewer nodes. On this small map they are not faster in milliseconds, because each node costs more work (haversine calculations for A*, two heaps for bidirectional). The time saving is expected to appear on larger maps.

## Project structure

```
include/   headers
src/       graph, min_heap, shortest_path, kd_tree, io, osm, main, benchmark
data/      OpenStreetMap map and sample data
web/       page that draws the route on a map
tests/     checks for each algorithm
docs/      screenshots
```

## Build and run

Needs a C++17 compiler such as g++.

Find a route between two coordinates:

```
g++ -std=c++17 -O2 -Iinclude src/main.cpp src/graph.cpp src/min_heap.cpp src/shortest_path.cpp src/kd_tree.cpp src/io.cpp src/osm.cpp -o route_planner
./route_planner data/map.osm 23.99238 85.35510 23.98813 85.36252
```

Run the benchmark:

```
g++ -std=c++17 -O2 -Iinclude src/benchmark.cpp src/graph.cpp src/min_heap.cpp src/shortest_path.cpp src/kd_tree.cpp src/io.cpp src/osm.cpp -o benchmark
./benchmark data/map.osm 200
```

Run the tests:

```