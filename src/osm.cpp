#include "osm.hpp"
#include <fstream>
#include <set>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

// Value of key="..." on one line of XML, or "" if it is not there.
static std::string attr(const std::string& line, const std::string& key) {
    std::string pattern = " " + key + "=\"";
    auto start = line.find(pattern);
    if (start == std::string::npos) return "";
    start += pattern.size();
    return line.substr(start, line.find('"', start) - start);
}

// The export puts one XML element on each line, so we read line by line.
Graph loadOsm(const std::string& file) {
    std::ifstream in(file);
    if (!in) throw std::runtime_error("cannot open " + file);

    const std::set<std::string> drivable = {
        "motorway", "motorway_link", "trunk", "trunk_link", "primary", "primary_link",
        "secondary", "secondary_link", "tertiary", "tertiary_link", "unclassified",
        "residential", "living_street", "service"};

    Graph g;
    std::unordered_map<std::string, std::pair<double, double>> coords;  // OSM id -> lat, lon
    std::unordered_map<std::string, int> ids;                          // OSM id -> graph id
    std::vector<std::string> refs;
    std::string line, highway, oneway;
    bool inWay = false, roundabout = false;

    auto idOf = [&](const std::string& ref) {
        auto it = ids.find(ref);
        if (it != ids.end()) return it->second;
        auto c = coords.at(ref);
        return ids[ref] = g.addNode(ref, c.first, c.second);
    };

    while (std::getline(in, line)) {
        if (line.find("<node ") != std::string::npos) {
            coords[attr(line, "id")] = {std::stod(attr(line, "lat")), std::stod(attr(line, "lon"))};
        } else if (line.find("<way ") != std::string::npos) {
            inWay = true;
            roundabout = false;
            refs.clear();
            highway.clear();
            oneway.clear();
        } else if (inWay && line.find("<nd ") != std::string::npos) {
            refs.push_back(attr(line, "ref"));
        } else if (inWay && line.find("<tag ") != std::string::npos) {
            std::string k = attr(line, "k"), v = attr(line, "v");
            if (k == "highway") highway = v;
            if (k == "oneway") oneway = v;
            if (k == "junction" && v == "roundabout") roundabout = true;
        } else if (inWay && line.find("</way>") != std::string::npos) {
            inWay = false;
            if (!drivable.count(highway)) continue;
            bool single = oneway == "yes" || oneway == "1" || oneway == "-1" ||
                          (roundabout && oneway != "no");
            for (std::size_t i = 1; i < refs.size(); ++i) {
                if (!coords.count(refs[i - 1]) || !coords.count(refs[i])) continue;
                int a = idOf(refs[i - 1]), b = idOf(refs[i]);
                if (oneway == "-1") std::swap(a, b);  // one-way against drawing order
                g.addEdge(a, b, haversineKm(g.node(a), g.node(b)), single);
            }
        }
    }
    if (g.size() == 0) throw std::runtime_error("no roads found in " + file);
    return g;
}