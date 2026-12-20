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

void ObjectManager::createObjectsFromGeoData(std::vector<std::reference_wrapper<GeoDataContainer>> geo_data) {
	double lat_offset = 0.0;
	double lon_offset = 0.0;
	for (auto& container_ref : geo_data) {
		std::vector<Mesh> meshes = {};
		GeoDataContainer& container = container_ref.get();
		std::vector<Way>& ways = container.getWays();
		std::vector<Node>& nodes = container.getNodes();
		switch (container.type()) {
		case GeoType::Street:
			lat_offset = nodes.at(0).getNodeData().lat * 500.0;
			lon_offset = nodes.at(0).getNodeData().lon * 500.0;
			// BAD the order of generation is needed for propper offset -> centering
			// meshes = geo_generation::geo_data_to_mesh::streetGeneration(container, lat_offset, lon_offset);
			break;
		case GeoType::Building:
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
