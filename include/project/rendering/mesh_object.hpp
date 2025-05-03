#pragma once

#include "..\geometry_generation\geometry_generation.hpp"

class MeshObject {
private:
	unsigned int VBO, VAO, EBO;
	Mesh mesh;

public:
	MeshObject(Mesh mesh_in) : mesh(mesh_in) {}
	void generatePlane(Vertecies* vertex_ptr, Indices* index_ptr, int rows = 1, int colums = 1);
	Vertecies& getVerteciesRef() { return std::get<Vertecies>(mesh); }
	Indices& getIndicesRef() { return std::get<Indices>(mesh); }
	void generate_RenderingBuffers();
	unsigned int& getVAO() { return VAO; };
	unsigned int& getEBO() { return EBO; };
};