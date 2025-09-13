#pragma once

#include <map>
#include <vector>

#include "project/geo_data_handling/geo_data_container.hpp"
#include "project/object_manager/object.hpp"
#include "rendering/mesh_object.hpp"

class ObjectManager {
private:
	std::map<std::string /*name*/, TriangleObject> objects;

public:
	void createObjects(std::vector<std::string>& name_in, std::vector<Mesh>& mesh_in, std::vector<Tags>& tags) noexcept;
	void createObjectsFromGeoData(std::vector<std::reference_wrapper<GeoDataContainer>> geo_data) noexcept;
	std::map<std::string, TriangleObject>& getAllObjects() noexcept { return objects; }
};