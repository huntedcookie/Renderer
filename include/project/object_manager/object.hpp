#pragma once

#include <string>

#include "..\rendering\mesh_object.hpp"

class Object {
private:
	std::string name;
	MeshObject mesh;

public:
	Object(std::string name_in, Mesh mesh_in) : mesh(mesh_in) {
		name = name_in;
		// mesh.generatePlane(mesh.getVerteciesPtr(), mesh.getIndicesPtr(), 2, 2);
		mesh.generate_RenderingBuffers();
	}
	MeshObject getMesh() { return mesh; }
};