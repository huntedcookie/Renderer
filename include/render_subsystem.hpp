#pragma once

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"

GLFWwindow* createWindow(unsigned int width, unsigned int height, const char* title);
GLFWwindow* initialize();
const char* vertexShader();
const char* fragmentShader();
void rendering(GLFWwindow* window, char infoLog[512]);
float generateVertecies();
unsigned int openGLCreateShader(const char* shader_source, int type, char infoLog[512]);
unsigned int openGLCreateProgram(unsigned int vertex_shader, unsigned int fragment_shader);

class Renderer {
private:
	char infoLog[512];

public:
	Renderer() {
		GLFWwindow* window = initialize();
		rendering(window, infoLog);
	}
	~Renderer() {
		// will be used to cleanup, once the renderer closes for what ever reason
	}
	char getInfoLog() { return infoLog[512]; }
};