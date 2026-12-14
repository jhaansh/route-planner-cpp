#pragma once
#include <string>
#include <vector>

struct Node { std::string name; double lat, lon; };
struct Edge { int to; double km; };

class Graph {
public:
    int addNode(const std::string& name, double lat, double lon);
    void addEdge(int from, int to, double km, bool oneWay = false);
    int size() const { return static_cast<int>(nodes_.size()); }
    const Node& node(int id) const { return nodes_.at(id); }
    const std::vector<Edge>& neighbors(int id) const { return adj_.at(id); }
    const std::vector<Edge>& incoming(int id) const { return radj_.at(id); }
private:
    std::vector<Node> nodes_;
    std::vector<std::vector<Edge>> adj_;   // roads leaving each node
    std::vector<std::vector<Edge>> radj_;  // roads arriving at each node
};

// Straight-line (great-circle) distance in km.
double haversineKm(const Node& a, const Node& b);