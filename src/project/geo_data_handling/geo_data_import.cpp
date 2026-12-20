#include <fstream>

#include <iostream>
#include <project/geo_data_handling/geo_data_import.hpp>
#include <string>

json geo_data_import::import_json(const std::string& path) {
	std::ifstream file(path);
	if (!file) {
		throw std::runtime_error("could not open geo data json at : " + path);
	}
	// TODO requires json content validations
	json json_content = json::parse(file);
	return json_content;
}

void geo_data_import::createWays(std::vector<Way>& ways, const auto& in_tags, const auto& nodes) {
	Tags tags = {};
	for (auto& elements : in_tags.items()) {
		tags.insert({elements.key(), elements.value()});
	}
	ways.emplace_back(tags, nodes);
}

std::tuple<std::vector<Node>, std::vector<Way>> geo_data_import::convertToGeoData(const json& json_content) {
	std::vector<Node> nodes;
	std::vector<Way> ways;
	for (const auto& item : json_content.items()) {
		if (item.key() != "elements") {
			continue;
		}
		for (const auto& value : item.value()) {
			auto data_type = value["type"];
			if (data_type == "node") {
				Node current_node({static_cast<long int>(value["id"]), value["lat"], value["lon"]});
				nodes.push_back(current_node);
			} else if (data_type == "way") {
				createWays(ways, value["tags"], value["nodes"]);
			}
		}
		return {nodes, ways};
	}
	return {nodes, ways}; // TODO how is the return if this is invalid? currently doubles prev.
}