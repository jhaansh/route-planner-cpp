#include "kd_tree.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace {
const double RAD = 3.14159265358979323846 / 180.0;

// The middle of each range is the root of that subtree.
void build(const Graph& g, std::vector<int>& ids, int lo, int hi, int depth) {
    if (hi - lo <= 1) return;
    int mid = (lo + hi) / 2;
    std::nth_element(ids.begin() + lo, ids.begin() + mid, ids.begin() + hi, [&](int a, int b) {
        return depth % 2 == 0 ? g.node(a).lat < g.node(b).lat : g.node(a).lon < g.node(b).lon;
    });
    build(g, ids, lo, mid, depth + 1);
    build(g, ids, mid + 1, hi, depth + 1);
}

void find(const Graph& g, const std::vector<int>& ids, int lo, int hi, int depth,
          double lat, double lon, int& best, double& bestDist) {
    if (lo >= hi) return;
    int mid = (lo + hi) / 2;
    const Node& n = g.node(ids[mid]);
    double scale = std::cos(lat * RAD);  // a degree of longitude is shorter than one of latitude
    double dLat = lat - n.lat, dLon = (lon - n.lon) * scale;
    double dist = dLat * dLat + dLon * dLon;
    if (dist < bestDist) { bestDist = dist; best = ids[mid]; }

    double diff = depth % 2 == 0 ? dLat : dLon;  // distance to the splitting line
    bool left = diff < 0;
    find(g, ids, left ? lo : mid + 1, left ? mid : hi, depth + 1, lat, lon, best, bestDist);
    if (diff * diff < bestDist)  // the other side could still hold a closer node
        find(g, ids, left ? mid + 1 : lo, left ? hi : mid, depth + 1, lat, lon, best, bestDist);
}
}  // namespace

KdTree::KdTree(const Graph& g) : g_(g) {
    for (int i = 0; i < g.size(); ++i) ids_.push_back(i);
    build(g_, ids_, 0, g.size(), 0);
}

int KdTree::nearest(double lat, double lon) const {
    if (ids_.empty()) throw std::out_of_range("empty k-d tree");
    int best = -1;
    double bestDist = std::numeric_limits<double>::infinity();
    find(g_, ids_, 0, static_cast<int>(ids_.size()), 0, lat, lon, best, bestDist);
    return best;
}