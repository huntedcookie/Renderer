#pragma once

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include "..\glm-src\glm\gtc\matrix_transform.hpp"
#include <array>
#include <iostream>
#include <vector>

GLFWwindow* createWindow();
GLFWwindow* initialize();
int openGLCreateShader();
std::string loadShaderFromFile();
int useShader();

class Camera {
private:
	glm::vec3 position;
	glm::vec3 camera_forward; // used later, when the camera does not automatically look at the 0,0,0 coord

public:
	Camera(glm::vec3 initial_position) { this->position = initial_position; }
	glm::vec3 getCameraPosition(void) { return position; }
	void setCameraPosition(glm::vec3 new_position) { position = new_position; }
	void moveCamera(glm::vec3 height_offset) { position += height_offset; }
};

void rendering(GLFWwindow* window, Camera camera);
class Renderer {
private:
	Camera camera = Camera(glm::vec3(0.0f, 2.0f, 3.0f));

public:
	Renderer() {
		GLFWwindow* window = initialize();
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		rendering(window, camera);
	}
	~Renderer() {
		// will be used to cleanup, once the renderer closes for what ever reason
	}
	Camera getCamera() { return camera; }
};

class MeshObject {
private:
	unsigned int VBO;
	unsigned int VAO;
	unsigned int EBO;

public:
	getVertecies();
	getIndices();
};

class MeshObject_1 : public MeshObject {
private:
	std::array<float, 12> vertices = {0.1f,	 0.1f,	0.0f,  // vertex 1
									  0.5f,	 -0.5f, 0.0f,  // vertex 2
									  -0.5f, -0.5f, 0.0f,  // vertex 3
									  -0.5f, 0.5f,	0.0f}; // vertex 4
	std::array<unsigned int, 6> indices = {0, 1, 3, 1, 2, 3};

public:
	std::array<float, 12> getVertecies() { return vertices; }
	std::array<unsigned int, 6> getIndices() { return indices; }
};

class DynamicMeshObject : public MeshObject {
private:
	std::vector<float> vertices;
	std::vector<unsigned int> indices;
	std::vector<float> generatePlaneVertices(int rows, int collumns) {
		int vertecies_needed = (rows + 1) * (collumns + 1);
		std::vector<float> vertecies_generated = {};
		for (int i = 0; i < vertecies_needed; i++) {
			float vertex_x_pos = i % (collumns + 1);
			float vertex_y_pos = floor(((rows + 1) / static_cast<float>(vertecies_needed)) * static_cast<float>(i));
			std::cout << vertex_x_pos << "   other   " << vertex_y_pos << std::endl;
			vertecies_generated.insert(vertecies_generated.end(), {vertex_x_pos, 0.0f, vertex_y_pos});
		}
		return vertecies_generated;
	}
	std::vector<unsigned int> generatePlaneIndices(int rows, int collumns) {}

public:
	DynamicMeshObject(int rows, int collumns) {
		vertices = generatePlaneVertices(rows, collumns); // needs a length not zero check
		indices = {0, 1, 3, 1, 2, 3};
	}

	std::vector<float> getVertecies() { return vertices; }
	std::vector<unsigned int> getIndices() { return indices; }
};