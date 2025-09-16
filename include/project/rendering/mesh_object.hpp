#pragma once

#include <glad/glad/glad.h>

#include "project/geometry_generation/geometry_generation.hpp"

class MeshObject {
private:
	unsigned int VBO, VAO, EBO;
	Mesh mesh;

public:
	MeshObject(Mesh mesh_in) : mesh(mesh_in) {}
	// ~MeshObject() { glDeleteBuffers(1, &VBO); }
	void generatePlane(Vertices& vertex_ptr, Indices& index_ptr, int rows = 1, int colums = 1) noexcept;
	void generateRenderingBuffers() noexcept;
	const Vertices& getVerticesRef() const noexcept { return std::get<Vertices>(mesh); }
	const Indices& getIndicesRef() const noexcept { return std::get<Indices>(mesh); }
	const int getVAO() const noexcept { return VAO; };
	const int getEBO() const noexcept { return EBO; };
};