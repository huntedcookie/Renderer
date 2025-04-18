#include "project/object_manager/object.hpp"
#include "project/rendering/mesh_object.hpp"
#include <project\object_manager.hpp>
#include <string>

void ObjectManager::createObject(std::vector<std::string> name_in, std::vector<Mesh> mesh_in) {
	for (unsigned int index = 0; index < mesh_in.size(); index++) {
		Object created_object(name_in[index] + std::to_string(index), mesh_in[index]);
		objects.insert({name_in[index] + std::to_string(index), created_object});
	}
}