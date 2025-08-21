#pragma once
#include <nlohmann/json.hpp>
#include <tuple>
#include <vector>

#include "project/geo_data_handling/geo_data_import.hpp"
#include "project/geo_data_handling/node.hpp"
#include "project/geo_data_handling/way.hpp"

using json = nlohmann::json;

class GeoDataManager {
private:
	std::vector<Node> nodes;
	std::vector<Way> ways;

	json import_json(const std::string path);
	// std::tuple<std::vector<Node>, std::vector<Way>> createNodesAndWays(std::basic_string<char> item); convert to geo
	// data should later be seperated from creating vectors, but I currently cant magae to do it
	// cant get the types to work
	std::tuple<std::vector<Node>, std::vector<Way>> convertToGeoData(json json_content);

public:
	void requestGeoData(/* TODO later Bounding Box or Source can be given here*/);
	std::vector<Node>& getNodes() noexcept { return nodes; };
	std::vector<Way>& getWays() noexcept { return ways; };
};