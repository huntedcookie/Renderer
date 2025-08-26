#include <string>

#include "project/geometry_generation/geometry_generation.hpp"
#include "project/object_manager.hpp"
#include "project/object_manager/object.hpp"
#include "project/rendering/mesh_object.hpp"

void ObjectManager::createObjects(
		std::vector<std::string>& names, std::vector<Mesh>& meshes, std::vector<Tags>& tags) noexcept {
	for (size_t index = 0; index < meshes.size(); index++) {
		std::string object_name = names[index] + std::to_string(index);
		Mesh object_mesh = meshes[index];
		Tags object_tag = tags[index];
		Object created_object(object_name, object_mesh, object_tag);
		objects.emplace(object_name, Object(object_name, object_mesh, object_tag));
	}
}

void ObjectManager::createObjectsFromGeoData(std::vector<std::reference_wrapper<GeoDataContainer>> geo_data) noexcept {
	for (auto& container_ref : geo_data) {
		GeoDataContainer& container = container_ref.get();
		std::vector<Way>& ways = container.getWays();
		std::vector<Node>& nodes = container.getNodes();

		std::vector<Mesh> meshes = geo_generation::geo_data_to_mesh::streetGeneration(nodes, ways);
		// streetGeneration should later be either that or building

		std::vector<std::string> names;
		std::vector<Tags> tags;

		for (const auto& way : ways) {
			names.push_back(way.getName());
			tags.push_back(way.getTags());
		}
		createObjects(names, meshes, tags);
	}
}