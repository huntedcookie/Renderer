// #pragma once
#ifndef input_management
#define input_management

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include <iostream>

namespace input_management {
	void processInput(GLFWwindow* window) {
		if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
			glfwSetWindowShouldClose(window, true);
		}
		if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
			std::cout << "RMB PRESSED" << std::endl;
		}
	}
} // namespace input_management
#endif
