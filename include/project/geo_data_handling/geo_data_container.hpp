#pragma once

#include "project/geo_data_handling/node.hpp"
#include "project/geo_data_handling/way.hpp"

class GeoDataContainer {
private:
	std::vector<Node> nodes;
	std::vector<Way> ways;

public:
	std::vector<Node>& getNodes() noexcept { return nodes; };
	std::vector<Way>& getWays() noexcept { return ways; };
};