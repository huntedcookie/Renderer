#pragma once

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include "..\glm-src\glm\gtc\matrix_transform.hpp"
#include <iostream>

GLFWwindow* createWindow();
GLFWwindow* initialize();
int openGLCreateShader();
std::string loadShaderFromFile();
int useShader();

class Camera {
private:
	glm::vec3 position;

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
};

class MeshObject_1 : public MeshObject {
private:
	// float vertices[12] = {0.5f,	 0.5f,	0.0f,  // vertex 1
	// 					  0.5f,	 -0.5f, 0.0f,  // vertex 2
	// 					  -0.5f, -0.5f, 0.0f,  // vertex 3
	// 					  -0.5f, 0.5f,	0.0f}; // vertex 4
	// unsigned int indices[6] = {0, 1, 3, 1, 2, 3};

public:
	float vertices[12] = {0.5f,	 0.5f,	0.0f,  // vertex 1
						  0.5f,	 -0.5f, 0.0f,  // vertex 2
						  -0.5f, -0.5f, 0.0f,  // vertex 3
						  -0.5f, 0.5f,	0.0f}; // vertex 4
	unsigned int indices[6] = {0, 1, 3, 1, 2, 3};
	// float getVertecies() { return vertices; }
	// unsigned int getIndices() { return indices; }
};
// class MeshObject_2 : public MeshObject {
// private:
// 	float vertices[12] = {0.5f,	 0.5f,	0.3f,  // vertex 1
// 						  0.5f,	 -0.5f, 0.3f,  // vertex 2
// 						  -0.5f, -0.5f, 0.3f,  // vertex 3
// 						  -0.5f, 0.5f,	0.3f}; // vertex 4
// 	unsigned int indices[6] = {0, 1, 3, 1, 2, 3};

// public:
// 	float getVertecies() { return vertices[]; }
// 	unsigned int getIndices() { return indices[]; }
// };