#include "io.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

static std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> out;
    std::stringstream ss(line);
    std::string cell;
    while (std::getline(ss, cell, ',')) {
        if (!cell.empty() && cell.back() == '\r') cell.pop_back();
        out.push_back(cell);
    }
    return out;
}

static std::ifstream openCsv(const std::string& file) {
    std::ifstream in(file);
    if (!in) throw std::runtime_error("cannot open " + file + " (run from the project folder)");
    std::string header;
    std::getline(in, header);
    return in;
}

// nodes: name,lat,lon (ids follow row order)   edges: from,to,km,oneway
Graph loadGraph(const std::string& nodesCsv, const std::string& edgesCsv) {
    Graph g;
    std::string line;
    auto nodes = openCsv(nodesCsv);
    while (std::getline(nodes, line)) {
        auto c = split(line);
        if (c.size() >= 3) g.addNode(c[0], std::stod(c[1]), std::stod(c[2]));
    }
    auto edges = openCsv(edgesCsv);
    while (std::getline(edges, line)) {
        auto c = split(line);
        if (c.size() >= 4)
            g.addEdge(std::stoi(c[0]), std::stoi(c[1]), std::stod(c[2]), std::stoi(c[3]) != 0);
    }
    return g;
}

void writeGeoJson(const Graph& g, const Result& r, const std::string& file) {
    std::ofstream out(file);
    if (!out) throw std::runtime_error("cannot write " + file);
    out.precision(10);
    out << R"({"type":"Feature","properties":{"km":)" << r.km
        << R"(},"geometry":{"type":"LineString","coordinates":[)";
    for (std::size_t i = 0; i < r.path.size(); ++i) {
        const Node& n = g.node(r.path[i]);
        out << (i ? "," : "") << '[' << n.lon << ',' << n.lat << ']';
    }
    out << "]}}\n";
}
