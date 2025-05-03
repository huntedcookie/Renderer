#pragma once
// #define GLM_ENABLE_EXPERIMENTAL // for any gtx or gtx package
// #include <../../../thirdparty/glad/glad/glad.h>

// #include "../build/_deps/glfw-src/include/GLFW/glfw3.h"

#include "./rendering/camera.hpp"
#include "./rendering/mesh_object.hpp"
#include "./rendering/render_subsystem.hpp"
#include ".\geometry_generation\geometry_generation.hpp"
#include "action_manager.hpp"
#include "geo_data_manager.hpp"
#include "object_manager.hpp"

class scene {
private:
	Camera camera = Camera(glm::vec3(0.0f, 2.0f, 3.0f));
	GLFWwindow* init();
	GLFWwindow* createWindow(unsigned int scr_width, unsigned int scr_height, const char* wnd_title);
	void onScreenRendering(GLFWwindow* window, Camera camera);

public:
	RenderManager render_manager;
	GeoDataManager geo_manager;
	ActionManager action_manager;
	ObjectManager object_manager;
	Camera& getCamera() { return camera; }
	scene() {
		GLFWwindow* window = init();
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		onScreenRendering(window, camera);
	}
};