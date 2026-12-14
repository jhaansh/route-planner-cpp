#include "graph.hpp"
#include <cmath>

int Graph::addNode(const std::string& name, double lat, double lon) {
    nodes_.push_back({name, lat, lon});
    adj_.emplace_back();
    radj_.emplace_back();
    return size() - 1;
}

void Graph::addEdge(int from, int to, double km, bool oneWay) {
    adj_.at(from).push_back({to, km});
    radj_.at(to).push_back({from, km});
    if (!oneWay) {
        adj_.at(to).push_back({from, km});
        radj_.at(from).push_back({to, km});
    }
}

double haversineKm(const Node& a, const Node& b) {
    const double R = 6371.0, RAD = 3.14159265358979323846 / 180.0;
    double dLat = (b.lat - a.lat) * RAD, dLon = (b.lon - a.lon) * RAD;
    double h = std::pow(std::sin(dLat / 2), 2) +
               std::cos(a.lat * RAD) * std::cos(b.lat * RAD) * std::pow(std::sin(dLon / 2), 2);
    return 2 * R * std::asin(std::sqrt(h));
}