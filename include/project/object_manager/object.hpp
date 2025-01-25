#pragma once

#include "..\rendering\mesh_object.hpp"

class Object {
private:
	MeshObject mesh;

public:
	Object() {
		// mesh = mesh_in;
		mesh.generatePlane(mesh.getVerteciesPtr(), mesh.getIndicesPtr(), 2, 2);
		mesh.generate_RenderingBuffers();
	}
	MeshObject getMesh() { return mesh; }
};