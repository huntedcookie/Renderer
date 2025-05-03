#include <../thirdparty/glad/glad/glad.h>

#include "project/geometry_generation/geometry_generation.hpp"
#include "project\rendering\mesh_object.hpp"

void MeshObject::generateRenderingBuffers() noexcept {
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, getVerteciesRef().size() * sizeof(float), getVerteciesRef().data(), GL_STATIC_DRAW);
	// std::cout << getVerteciesRef().size() * sizeof(float) << std::endl;
	// std::cout << getVerteciesRef().data() << std::endl;
	// std::cout << "---------------------" << std::endl;
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(
			GL_ELEMENT_ARRAY_BUFFER, getIndicesRef().size() * sizeof(size_t), getIndicesRef().data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
}

void MeshObject::generatePlane(Vertecies& vertex_ptr, Indices& index_ptr, int rows, int colums) noexcept {
	Mesh mesh = geo_generation::plane_generation::generatePlane(rows, colums);
	Vertecies vertecies = std::get<0>(mesh);
	Indices indices = std::get<1>(mesh);
	vertex_ptr.insert(vertex_ptr.end(), vertecies.begin(), vertecies.end());
	index_ptr.insert(index_ptr.end(), indices.begin(), indices.end());
	vertex_ptr.shrink_to_fit();
	index_ptr.shrink_to_fit();
}
