#include "project/object_manager/object.hpp"
#include "project/rendering/mesh_object.hpp"
#include <project\object_manager.hpp>
#include <string>

void ObjectManager::createObject(std::string&& name_in, const std::vector<Mesh>& mesh_in) {
	for (unsigned int index = 0; index < mesh_in.size(); index++) {
		Object created_object(name_in + std::to_string(index), mesh_in.at(index));
		objects.insert({name_in + std::to_string(index), created_object});
	}
}