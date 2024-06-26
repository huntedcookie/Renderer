#pragma once

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"

namespace window_management {
	GLFWwindow* createWindow(unsigned int width, unsigned int height, const char* title);

	class GenericWindow {
	private:
		GLFWwindow* window = NULL;

	public:
		GenericWindow(unsigned int window_width, unsigned int window_height, const char* window_title) {
			window = createWindow(window_width, window_height, window_title);
		}
		~GenericWindow() {
			// might later want to close shader files here
		}
		GLFWwindow* getWindow() { return window; };
		// void framebuffer_size_callback(int width, int height);
	};

	class MainWindow : public GenericWindow {
		using GenericWindow::GenericWindow;
		// I'll likely need more specific functions for the main window, those need to be prototyped here
	};
} // namespace window_management