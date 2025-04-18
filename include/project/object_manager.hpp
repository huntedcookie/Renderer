#pragma once

#include <map>
#include <vector>

#include ".\object_manager\object.hpp"
#include "rendering/mesh_object.hpp"

class ObjectManager {
private:
	std::map<std::string /*name*/, Object> objects;

public:
	//&& for string to avoid copy of string, const & for vector to avoid copy
	void createObject(std::string&& name_in, const std::vector<Mesh>& mesh_in);
	std::map<std::string, Object> getAllObjects() { return objects; }
};