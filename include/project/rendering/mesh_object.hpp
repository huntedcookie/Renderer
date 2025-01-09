#pragma once

#include "..\geometry_generation\geometry_generation.hpp"

class MeshObject {
private:
	unsigned int VBO, VAO, EBO;
	Vertecies vertices;
	Indices indices;
	void generate_RenderingBuffers(Vertecies, Indices);

public:
	MeshObject() {}
	void generatePlane(Vertecies* vertex_ptr, Indices* index_ptr, int rows = 1, int colums = 1);
	Vertecies getVertecies() { return vertices; }
	Indices getIndices() { return indices; }
	Vertecies* getVerteciesPtr() { return &vertices; }
	Indices* getIndicesPtr() { return &indices; }
	void generate_RenderingBuffers();
	unsigned int getVAO() { return VAO; };
};