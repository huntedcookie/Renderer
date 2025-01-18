#pragma once

#include <vector>

#include ".\rendering\mesh_object.hpp"

class ObjectManager {
private:
	std::vector<MeshObject> objects;

public:
	void createMesh(MeshObject mesh);
	MeshObject getMesh(int index) { return objects[index]; }
};