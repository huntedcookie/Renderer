#pragma once

#include "project/geo_data_handling/node.hpp"
#include "project/geo_data_handling/way.hpp"

enum class GeoType { Street, Building, Unknown };

class GeoDataContainer {
private:
	std::vector<Node> nodes;
	std::vector<Way> ways;

public:
	virtual ~GeoDataContainer() = default;
	virtual GeoType type() const noexcept { return GeoType::Unknown; }
	std::vector<Node>& getNodes() noexcept { return nodes; };
	std::vector<Way>& getWays() noexcept { return ways; };
};

class StreetDataContainer : public GeoDataContainer {
public:
	GeoType type() const noexcept override { return GeoType::Street; }
};
class BuildingDataContainer : public GeoDataContainer {
public:
	GeoType type() const noexcept override { return GeoType::Building; }
};