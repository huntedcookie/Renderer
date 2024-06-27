#pragma once

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"

GLFWwindow* createWindow(unsigned int width, unsigned int height, const char* title);
GLFWwindow* initialize();
const char* vertexShader();
const char* fragmentShader();
void rendering(GLFWwindow* window, char infoLog[512]);
void programLinkingCheck(unsigned int linked_program, char info_log[512]);
void compileCheck(unsigned int compiled_shader, char info_log[512]);
float generateVertecies();

class Renderer {
private:
	char infoLog[512];

public:
	Renderer() {
		GLFWwindow* window = initialize();
		rendering(window, infoLog);
	}
	char getInfoLog() { return infoLog[512]; }
};