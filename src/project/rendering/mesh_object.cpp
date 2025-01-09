#include <../thirdparty/glad/glad/glad.h>

#include "project\rendering\mesh_object.hpp"

void MeshObject::generate_RenderingBuffers() {
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), &vertices.front(), GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices.front(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
}

void MeshObject::generatePlane(Vertecies* vertex_ptr, Indices* index_ptr, int rows, int colums) {
	auto [vertecies, indices] = geo_generation::plane_generation::generatePlane(rows, colums);
	vertex_ptr->insert(vertex_ptr->end(), vertecies.begin(), vertecies.end());
	index_ptr->insert(index_ptr->end(), indices.begin(), indices.end());
	vertex_ptr->shrink_to_fit();
	index_ptr->shrink_to_fit();
}
