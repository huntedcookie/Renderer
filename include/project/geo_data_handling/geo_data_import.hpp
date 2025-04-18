#pragma once
#include <nlohmann/json.hpp>
#include <tuple>
#include <vector>

#include "./node.hpp"
#include "./way.hpp"

using json = nlohmann::json;

namespace geo_data_import {
	json import_json(const std::string& path);
	std::tuple<std::vector<Node>, std::vector<Way>> convertToGeoData(json json_content);
} // namespace geo_data_import