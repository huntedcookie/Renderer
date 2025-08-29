#include <array>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "project/geo_data_manager.hpp"

using json = nlohmann::json;

void GeoDataManager::requestGeoData(const std::string json_path, GeoDataContainer& geo_data) {
	std::vector<Node>& ptr_nodes = geo_data.getNodes();
	std::vector<Way>& ptr_ways = geo_data.getWays();
	auto [node_objects, way_objects] = geo_data_import::convertToGeoData(geo_data_import::import_json(json_path));

	ptr_nodes.insert(ptr_nodes.end(), node_objects.begin(), node_objects.end());
	ptr_ways.insert(ptr_ways.end(), way_objects.begin(), way_objects.end());
}

StreetDataContainer& GeoDataManager::getStreetData() { return street_data; }
BuildingDataContainer& GeoDataManager::getBuildingData() { return building_data; }

void GeoDataManager::requestBuildingData() {
	requestGeoData("../examples/geo_data/geo_data_building_example.json", building_data);
}
void GeoDataManager::requestStreetData() { requestGeoData("../examples/geo_data/geo_data_example.json", street_data); }