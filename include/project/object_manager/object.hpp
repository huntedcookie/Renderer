#pragma once

#include <string>

#include "project/rendering/mesh_object.hpp"

class Object {
private:
	std::string name;
	MeshObject mesh;
	Tags tags;

public:
	Object(std::string name, MeshObject mesh, Tags tags) : name(name), mesh(mesh), tags(tags) {
		this->mesh.generateRenderingBuffers();
	}
	MeshObject& getMeshRef() noexcept { return mesh; }
	Tags& getTags() noexcept { return tags; }
};