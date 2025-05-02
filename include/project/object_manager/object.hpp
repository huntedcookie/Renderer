#pragma once

#include <string>

#include "..\rendering\mesh_object.hpp"

class Object {
private:
	std::string name;
	MeshObject mesh;
	Tags tags;

public:
	Object(std::string name, MeshObject mesh, Tags tags) : mesh(mesh), tags(tags), name(name) {
		this->mesh.generate_RenderingBuffers();
	}
	MeshObject getMesh() { return mesh; }
	MeshObject& getMeshPtr() { return mesh; }
	Tags getTags() { return tags; }
};