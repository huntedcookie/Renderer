// #pragma once
#ifndef input_management
#define input_management

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"

namespace input_management {
	void processInput(GLFWwindow* window) {
		if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
			glfwSetWindowShouldClose(window, true);
	}
} // namespace input_management
#endif
