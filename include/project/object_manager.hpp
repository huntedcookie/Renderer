#pragma once

#include <map>
#include <vector>

#include "project/object_manager/object.hpp"
#include "rendering/mesh_object.hpp"

class ObjectManager {
private:
	std::map<std::string /*name*/, Object> objects;

public:
	void createObject(std::vector<std::string> name_in, std::vector<Mesh> mesh_in, std::vector<Tags> tags) noexcept;
	std::map<std::string, Object>& getAllObjects() noexcept { return objects; }
};