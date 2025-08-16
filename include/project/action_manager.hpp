#pragma once

#include "./action_handling/camera_actions.hpp"
#include "./input_handling/input_handler.hpp"

class ActionManager {
private:
	double lastX = 400, lastY = 300;
	bool firstMouse = true;
	GLFWcursorposfun imgui_cursor_callback = nullptr;

public:
	void solveActions(GLFWwindow* window, Camera* ptr_camera) noexcept;
	static void mouseCallback(GLFWwindow* window, double xpos, double ypos);
	void onMouseMove(GLFWwindow* window, double xpos, double ypos, Camera* camera);
	void setImGuiCursortCallback(GLFWcursorposfun imGui_cursor_callback_new) {
		imgui_cursor_callback = imGui_cursor_callback_new;
	}
};

struct MouseCallbackData {
	ActionManager* action_manager_ptr;
	Camera* camera_ptr;
	GLFWcursorposfun imgui_ptr;
};