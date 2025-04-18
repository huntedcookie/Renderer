#include <fstream>

#include <iostream>
#include <project\geo_data_handling\geo_data_import.hpp>
#include <string>

json geo_data_import::import_json(const std::string path) {
	// TODO requires validations
	std::ifstream file(path);
	json json_content = json::parse(file);
	return json_content;
}

std::tuple<std::vector<Node>, std::vector<Way>> geo_data_import::convertToGeoData(json json_content) {
	std::vector<Node> nodes;
	std::vector<Way> ways;
	for (const auto& item : json_content.items()) {
		if (item.key() != "elements") {
			continue;
		}
		for (const auto& value : item.value()) {
			if (value["type"] == "node") {
				Node current_node({static_cast<long int>(value["id"]), value["lat"], value["lon"]});
				nodes.push_back(current_node);
			} else if (value["type"] == "way") {
				// for (auto& element : value["tags"].items()) {
				// 	// tags.push_back(element.key())
				// 	std::cout << element.key() << "   " << element.value() << std::endl;
				// }
				std::vector<std::string> tags = {value["tags"]["name"]};
				// std::tuple<std::vector<string>, std::vector<string>> tags = {value["tags"]["name"], "TEST"};
				Way current_way(tags, value["nodes"]);
				ways.push_back(current_way);
			}
		}
		return {nodes, ways};
	}
	return {nodes, ways}; // TODO how is the return if this is invalid? currently doubles prev.
}