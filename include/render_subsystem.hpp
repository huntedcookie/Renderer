#pragma once

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include "..\glm-src\glm\gtc\matrix_transform.hpp"
#include "geometry_generation.hpp"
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
		// i.e. removing programs etc
	}
	Camera getCamera() { return camera; }
};

class MeshObject {
private:
	unsigned int VBO, VAO, EBO; // not yet implementet
	unsigned int rows, colums;
	std::vector<float> vertices;
	std::vector<unsigned int> indices;
	void generate_RenderingBuffers(std::vector<float>, std::vector<unsigned int>);

public:
	MeshObject(int rows_in, int collumns_in) {
		rows = rows_in;
		colums = collumns_in;
	}
	void generatePlaneVertecies() { vertices = geo_generation::generatePlaneVertices(rows, colums); }
	void generatePlaneIndices() { indices = geo_generation::generatePlaneIndices(rows, colums); }

	// vertices = geo_generation::generatePlaneVertices(rows, collumns, vertices); // needs a length != zero check
	// indices = geo_generation::generatePlaneIndices(rows, collumns, indices);	  // needs a length != zero check
	std::vector<float> getVertecies() { return vertices; }
	std::vector<unsigned int> getIndices() { return indices; }
	// generate_RenderingBuffers();
	// unsigned int getVAO() { return VAO; };
};