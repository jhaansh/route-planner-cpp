#include <exception>
#include <iostream>
#include <string>
#include "io.hpp"
#include "kd_tree.hpp"
#include "osm.hpp"

// Usage: route_planner <map.osm> <startLat> <startLon> <endLat> <endLon>
int main(int argc, char* argv[]) {
    try {
        if (argc != 6) {
            std::cout << "Usage: route_planner map.osm startLat startLon endLat endLon\n";
            return 1;
        }
        Graph g = loadOsm(argv[1]);
        std::cout << "Loaded " << g.size() << " road points\n";

        KdTree tree(g);
        int src = tree.nearest(std::stod(argv[2]), std::stod(argv[3]));
        int dst = tree.nearest(std::stod(argv[4]), std::stod(argv[5]));

        Result r = dijkstra(g, src, dst);
        if (r.path.empty()) { std::cout << "No route, try other points\n"; return 0; }
        std::cout << "Dijkstra: " << r.km << " km, " << r.visited << " nodes visited\n";

        Result a = aStar(g, src, dst);
        std::cout << "A*:       " << a.km << " km, " << a.visited << " nodes visited\n";
        writeGeoJson(g, r, "output/route.geojson");
        
        Result b = bidirectionalDijkstra(g, src, dst);
        std::cout << "Bidirectional: " << b.km << " km, " << b.visited << " nodes visited\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
}