#include <glad/glad.h>

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include <input_management.hpp>
#include <window_management.hpp>

int main() {
	glfwInit();
	window_management::MainWindow MainWindow(400, 400, "Hello World");
	GLFWwindow* main_window = MainWindow.getWindow();

	while (!glfwWindowShouldClose(main_window)) {
		input_management::processInput(main_window);

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glfwSwapBuffers(main_window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}
