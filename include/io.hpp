#pragma once
#include <string>
#include "graph.hpp"
#include "shortest_path.hpp"

Graph loadGraph(const std::string& nodesCsv, const std::string& edgesCsv);
void writeGeoJson(const Graph& g, const Result& r, const std::string& file);
