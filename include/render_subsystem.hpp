#pragma once

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include "..\glm-src\glm\gtc\matrix_transform.hpp"

GLFWwindow* createWindow();
GLFWwindow* initialize();
void rendering(GLFWwindow* window);
int openGLCreateShader();
std::string loadShaderFromFile();
int useShader();

class Camera {
private:
	glm::vec3 position;

public:
	Camera(glm::vec3 initial_position) { this->position = initial_position; }
	glm::vec3 getPosition();
};

class Renderer {
private:
public:
	Renderer() {
		GLFWwindow* window = initialize();
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		rendering(window);
	}
	~Renderer() {
		// will be used to cleanup, once the renderer closes for what ever reason
	}
};