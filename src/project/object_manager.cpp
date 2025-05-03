#include "project/object_manager/object.hpp"
#include "project/rendering/mesh_object.hpp"
#include <project\object_manager.hpp>
#include <string>

void ObjectManager::createObject(
		std::vector<std::string> name, std::vector<Mesh> mesh, std::vector<Tags> tags) noexcept {
	for (unsigned int index = 0; index < mesh.size(); index++) {
		std::string object_name = name[index] + std::to_string(index);
		Mesh object_mesh = mesh[index];
		Tags object_tags = tags[index];
		Object created_object(object_name, object_mesh, object_tags);
		objects.insert({object_name, created_object});
	}
}