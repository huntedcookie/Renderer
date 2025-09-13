#pragma once

#include <memory>

#include "action_manager.hpp"
#include "geo_data_manager.hpp"
#include "object_manager.hpp"
#include "project/rendering/camera.hpp"
#include "project/rendering/render_subsystem.hpp"
#include "rendering/imgui_subsystem.hpp"

class scene {
private:
	std::unique_ptr<ImGuiManager> imgui_manager;
	const glm::vec3 initial_position = glm::vec3(0.0f, 2.0f, 3.0f);
	const glm::vec3 up_vector = glm::vec3(0.0f, 1.0f, 0.0f);

	GLFWwindow* init() noexcept;
	static void framebuffer_size_callback(GLFWwindow* window, int width, int height) noexcept;
	GLFWwindow* createWindow(unsigned int scr_width, unsigned int scr_height, const char* wnd_title);
	void onScreenRendering(GLFWwindow* window);
	void mouseCallbackSetup(
			GLFWwindow* window, ActionManager& action_manager, Camera& camera, MouseCallbackData& callback_data);

	Camera camera = Camera(initial_position, up_vector, -90.0f, 0.0f, 0.1f, 0.02f);
	MouseCallbackData callback_data;
	RenderManager render_manager;
	GeoDataManager geo_manager;
	ActionManager action_manager;
	ObjectManager object_manager;

public:
	const Camera& getCamera() const noexcept { return camera; }
	Camera& getCamera() noexcept { return camera; }
	scene(bool create_imgui) {
		GLFWwindow* window = init();
		if (create_imgui) {
			imgui_manager = std::make_unique<ImGuiManager>(window);
		}
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		onScreenRendering(window);
	}
};