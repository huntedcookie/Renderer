#pragma once

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
// #include "./camera.hpp"
#include "./render_subsystem.hpp"

class Renderer {
private:
	Camera camera = Camera(glm::vec3(0.0f, 2.0f, 3.0f));

public:
	Renderer() {
		GLFWwindow* window = initialize();
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		onScreenRendering(window, camera);
	}
	~Renderer() {
		// will be used to cleanup, once the renderer closes for what ever reason
		// i.e. removing programs etc
	}
	Camera getCamera() { return camera; }
};