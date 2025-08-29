#pragma once
#include <nlohmann/json.hpp>
#include <tuple>
#include <vector>

#include "project/geo_data_handling/geo_data_container.hpp"
#include "project/geo_data_handling/geo_data_import.hpp"

// using json = nlohmann::json;

class GeoDataManager {
private:
	std::vector<Node> nodes;
	std::vector<Way> ways;

	StreetDataContainer street_data;
	BuildingDataContainer building_data;

	void requestGeoData(const std::string json_path, GeoDataContainer& geo_data);

public:
	StreetDataContainer& getStreetData();
	BuildingDataContainer& getBuildingData();
	void requestBuildingData();
	void requestStreetData();
};