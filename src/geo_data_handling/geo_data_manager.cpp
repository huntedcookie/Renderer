#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>

#include <geo_data_handling/geo_data_manager.hpp>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

using json = nlohmann::json;

json GeoDataManager::import_json(const std::string path) {
	// TODO requires validations
	std::ifstream file(path);
	json json_content = json::parse(file);
	return json_content;
}

std::tuple<std::vector<Node>, std::vector<Way>> GeoDataManager::convertToGeoData(json json_content) {
	std::vector<Node> nodes;
	std::vector<Way> ways;
	for (const auto& item : json_content.items()) {
		if (item.key() != "elements") {
			continue;
		}
		for (const auto& value : item.value()) {
			auto test = item.value();
			if (value["type"] == "node") {
				Node current_node(
						{static_cast<int>(value["id"]), static_cast<int>(value["lat"]),
						 static_cast<int>(value["lon"])});
				nodes.push_back(current_node);
			} else if (value["type"] == "way") {
				Way current_way(value["nodes"]);
				ways.push_back(current_way);
			}
		}
		return {nodes, ways};
	}
	// TODO how is the return if this is invalid?
}

void GeoDataManager::requestGeoData() {
	std::vector<Node>* ptr_nodes = getNodes();
	std::vector<Way>* ptr_ways = getWays();
	const std::string json_path = "../../examples/geo_data/geo_data_example.json";
	auto [node_objects, way_objects] = convertToGeoData(import_json(json_path));

	ptr_nodes->insert(ptr_nodes->end(), node_objects.begin(), node_objects.end());
	ptr_ways->insert(ptr_ways->end(), way_objects.begin(), way_objects.end());
}