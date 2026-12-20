#include <string>

#include "project/geometry_generation/geometry_generation.hpp"
#include "project/object_manager.hpp"
#include "project/object_manager/object.hpp"
#include "project/rendering/mesh_object.hpp"

void ObjectManager::createObjects(std::vector<std::string>& names, std::vector<Mesh>& meshes, std::vector<Tags>& tags) {
	size_t names_length = names.size();
	size_t meshes_length = meshes.size();
	size_t tags_length = tags.size();
	// if (names_length != meshes_length || names_length != tags_length) {
	// 	throw std::runtime_error("names, tags or meshes do not have the same size");
	// }
	for (size_t index = 0; index < meshes.size(); index++) {
		std::string object_name = names[index] + std::to_string(index);
		Mesh& object_mesh = meshes[index];
		Tags& object_tag = tags[index];
		objects.emplace(object_name, TriangleObject(object_name, object_mesh, object_tag));
	}
}
std::array<double, 2>
ObjectManager::centerCoordinates(const std::vector<std::reference_wrapper<GeoDataContainer>>& geo_data) {
	std::vector<double> lat_to_check = {};
	std::vector<double> lon_to_check = {};
	for (auto& container_ref : geo_data) {
		GeoDataContainer& container = container_ref.get();
		std::vector<Node>& nodes = container.getNodes();
		if (nodes.empty()) {
			continue;
		}
		for (auto& node : nodes) {

			lat_to_check.emplace_back(node.getNodeData().lat);
			lon_to_check.emplace_back(node.getNodeData().lon);
		}
	}
	std::cout << "lat to check size : " << lat_to_check.size() << "\n";
	std::cout << "lon to check size : " << lon_to_check.size() << "\n";
	const auto [lat_min, lat_max] = std::minmax_element(lat_to_check.begin(), lat_to_check.end());
	const auto [lon_min, lon_max] = std::minmax_element(lon_to_check.begin(), lon_to_check.end());
	std::cout << "latmin : " << *lat_min << " \nlat_max : " << *lat_max << " \nlon_min : " << *lon_min
			  << " \nlon_max : " << *lon_max << "\n";

	return {(*lat_min + *lat_max) / 2.0, (*lon_min + *lon_max) / 2.0};
}

void ObjectManager::createObjectsFromGeoData(std::vector<std::reference_wrapper<GeoDataContainer>> geo_data) {
	auto [lat_offset, lon_offset] = centerCoordinates(geo_data);
	for (auto& container_ref : geo_data) {
		std::cout << "test \n";
		std::vector<Mesh> meshes = {};
		GeoDataContainer& container = container_ref.get();
		std::vector<Way>& ways = container.getWays();
		std::vector<Node>& nodes = container.getNodes();
		switch (container.type()) {
		case GeoType::Street:
			lat_offset = nodes.at(0).getNodeData().lat;
			lon_offset = nodes.at(0).getNodeData().lon;
			// BAD the order of generation is needed for propper offset -> centering
			// meshes = geo_generation::geo_data_to_mesh::streetGeneration(container, lat_offset, lon_offset);
			break;
		case GeoType::Building:
			// std::cout << "position : " << nodes.at(0).getNodeData().lat << "\n";
			std::cout << "offset : " << lat_offset << "\n";
			meshes = geo_generation::geo_data_to_mesh::buildingGeneration(container, lat_offset, lon_offset);
			break;
		default:
			std::cout << "UNKNOWN CONTAINER\n";
			break;
		}

		std::vector<std::string> names;
		std::vector<Tags> tags;

		for (const auto& way : ways) {
			names.push_back(way.getName());
			tags.push_back(way.getTags());
		}
		createObjects(names, meshes, tags);
	}
}
