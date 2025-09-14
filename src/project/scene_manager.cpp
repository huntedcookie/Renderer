#include <glad/glad/glad.h>
#include <iostream>
#include <string>


#include "project/action_manager.hpp"
#include "project/object_manager.hpp"
#include "project/object_manager/object.hpp"
#include "project/rendering/render_subsystem.hpp"

#include "project/scene_manager.hpp"

void scene::framebuffer_size_callback(GLFWwindow* window, int width, int height) noexcept {
	glViewport(0, 0, width, height);
}

GLFWwindow* scene::createWindow(unsigned int scr_width, unsigned int scr_height, const char* wnd_title) {
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(scr_width, scr_height, wnd_title, NULL, NULL);
	if (window == NULL) {
		glfwTerminate();
		throw std::runtime_error("Failed to create GLFW window");
	}
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		throw std::runtime_error("Failed to create GLFW window");
	}
	return window;
}

GLFWwindow* scene::init() noexcept {
	glfwInit();
	GLFWwindow* window = createWindow(1000, 1000, "Hello World");
	glfwMaximizeWindow(window);
	return window;
}

void scene::mouseCallbackSetup(
		GLFWwindow* window, ActionManager& action_manager, Camera& camera, MouseCallbackData& callback_data) {
	callback_data = {
			.action_manager_ptr = &action_manager,
			.camera_ptr = &camera,
			.imgui_ptr = glfwSetCursorPosCallback(window, nullptr),
	};
	glfwSetWindowUserPointer(window, &callback_data);
	glfwSetCursorPosCallback(window, action_manager.mouseCallback);
}

void scene::onScreenRendering(GLFWwindow* window) {
	int shader_red_program = scene::render_manager.useShader(
			"../include/Shaders/vertex_shader_red.glsl", "../include/Shaders/fragment_shader.glsl");
	int shader_blue_program = render_manager.useShader(
			"../include/Shaders/vertex_shader_blue.glsl", "../include/Shaders/fragment_shader_blue.glsl");
	{
		scene::geo_manager.requestStreetData();
		scene::geo_manager.requestBuildingData();
		std::vector<std::reference_wrapper<GeoDataContainer>> geo_data = {
				scene::geo_manager.getStreetData(), scene::geo_manager.getBuildingData()};
		scene::object_manager.createObjectsFromGeoData(geo_data);
	}

	mouseCallbackSetup(window, this->action_manager, this->getCamera(), this->callback_data);
	std::string debug_tags_text;
	const char* street_name = "street name not set";

	auto objects = scene::object_manager.getAllObjects();

	while (!glfwWindowShouldClose(window)) {
		scene::action_manager.solveActions(window, &this->camera); // is currently framebased-> bad

		glClear(GL_COLOR_BUFFER_BIT);

		if (imgui_manager) {
			imgui_manager->createFrame();
		}

		glm::mat4 mvp = render_manager.mvp_matrix(this->camera);

		for (auto& [object_name, render_object] : objects) {
			// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE_STRIP);
			unsigned int matrix_id = glGetUniformLocation(
					shader_blue_program, "mvp"); // needs to be redone when an object manager exists
			unsigned int debug_highlight = glGetUniformLocation(
					shader_blue_program, "debug_highlight");		// needs to be redone when an object manager exists
			glUniformMatrix4fv(matrix_id, 1, GL_FALSE, &mvp[0][0]); // needs to be redone when an object manager exists
			glUniform1i(debug_highlight, 0);
			switch (render_object.type()) {
			case ObjectType::TriangleObject:
				render_manager.rendering(shader_blue_program, mvp, render_object.getMeshRef());
				break;
			case ObjectType::LineObject:
				render_manager.rendering(shader_blue_program, mvp, render_object.getMeshRef(), RenderMode::Lines);
				break;
			default:
				std::cout << "OBJECT NOT RENDERED: " << object_name << " : " << static_cast<int>(render_object.type())
						  << std::endl;
				break;
			}
			Tags object_tags = render_object.getTags();
		}

		if (imgui_manager) {
			imgui_manager->renderContent();
		}

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
}