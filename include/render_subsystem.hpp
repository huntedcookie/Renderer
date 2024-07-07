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