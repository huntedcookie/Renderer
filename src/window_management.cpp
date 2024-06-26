#include <glad/glad.h>

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include <iostream>
#include <window_management.hpp>

// void framebuffer_size_callback(int width, int height){glViewport(0, 0, width, height)}

GLFWwindow* window_management::createWindow(unsigned int SCR_WIDTH, unsigned int SCR_HEIGHT, const char* WND_TITLE) {
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, WND_TITLE, NULL, NULL);
	if (window == NULL) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		std::exception();
	}
	glfwMakeContextCurrent(window);
	// glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		std::exception();
	}
	return window;
}
