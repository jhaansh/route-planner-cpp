#pragma once
#include <string>
#include "graph.hpp"

// Loads the drivable roads from an OpenStreetMap .osm (XML) export.
Graph loadOsm(const std::string& file);