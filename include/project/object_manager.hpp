#pragma once

#include <map>
#include <vector>

#include ".\object_manager\object.hpp"
#include "rendering/mesh_object.hpp"

class ObjectManager {
private:
	std::map<std::string /*name*/, Object> objects;

public:
	void createObject(std::string name_in, Mesh mesh_in);
	std::map<std::string, Object> getAllObjects() { return objects; }
};