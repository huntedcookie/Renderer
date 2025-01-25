#pragma once

#include <vector>

#include ".\object_manager\object.hpp"
#include "rendering/mesh_object.hpp"

class ObjectManager {
private:
	std::vector<Object> objects;

public:
	void createObject();
	std::vector<Object> getAllObjects() { return objects; }
};