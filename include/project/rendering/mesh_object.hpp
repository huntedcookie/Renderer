#pragma once

#include "project/geometry_generation/geometry_generation.hpp"

class MeshObject {
private:
	unsigned int VBO, VAO, EBO;
	Mesh mesh;

public:
	MeshObject(Mesh mesh_in) : mesh(mesh_in) {}
	void generatePlane(Vertecies& vertex_ptr, Indices& index_ptr, int rows = 1, int colums = 1) noexcept;
	const Vertecies& getVerteciesRef() const noexcept { return std::get<Vertecies>(mesh); }
	const Indices& getIndicesRef() const noexcept { return std::get<Indices>(mesh); }
	void generateRenderingBuffers() noexcept;
	const int getVAO() const noexcept { return VAO; };
	const int getEBO() const noexcept { return EBO; };
};