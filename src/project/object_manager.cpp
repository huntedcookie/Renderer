#include "project/object_manager/object.hpp"
#include "project/rendering/mesh_object.hpp"
#include <project\object_manager.hpp>

void ObjectManager::createObject(std::string name_in, Mesh mesh_in) {
	Object created_object(name_in, mesh_in);
	objects.insert({name_in, created_object});
}