#include <array>
#include <fstream>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

#include <project\geo_data_manager.hpp>

using json = nlohmann::json;

void GeoDataManager::requestGeoData() {
	std::vector<Node>& nodes = getNodes();
	std::vector<Way>* ptr_ways = getWays();
	const std::string json_path = "../../examples/geo_data/geo_data_example.json";
	auto [node_objects, way_objects] = geo_data_import::convertToGeoData(geo_data_import::import_json(json_path));

	nodes = node_objects;
	nodes.insert(nodes->end(), node_objects.begin(), node_objects.end());
	ptr_ways->insert(ptr_ways->end(), way_objects.begin(), way_objects.end());
}