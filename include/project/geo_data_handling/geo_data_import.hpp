#pragma once
#include <nlohmann/json.hpp>
#include <tuple>
#include <vector>

#include "./node.hpp"
#include "./way.hpp"

using json = nlohmann::json;

namespace geo_data_import {
	json import_json(const std::string& path);
	std::tuple<std::vector<Node>, std::vector<Way>> convertToGeoData(const json& json_content);
	void createWays(std::vector<Way>& ways, const auto& in_tags, const auto& nodes);
	NodeData transformToGridCoordinates(NodeData node_data);
	double degreesToRadians(const double& degree);
} // namespace geo_data_import