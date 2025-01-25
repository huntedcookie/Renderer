#include "project/object_manager/object.hpp"
#include <project\object_manager.hpp>

void ObjectManager::createObject() {
	Object new_object;
	objects.push_back(new_object);
}