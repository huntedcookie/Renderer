#include "project/action_manager.hpp"
#include "project/action_handling/camera_actions.hpp"
#include "project/input_handling/input_handler.hpp"

#include <iostream>

void ActionManager::solveActions(GLFWwindow* window, Camera* ptr_camera) noexcept {
	std::vector<actions_list> actions = input_handling::inputMapping(window);
	// extemely bad because it assumes only those actions, a more generic solution would be good
	for (unsigned int i = 0; i < actions.size(); i++) {
		if (actions[i] == camera_rotate) {
			ptr_camera->updateCameraVectors();
		} else {
			cam_translation::moveCamera(actions[i], ptr_camera);
		}
	}
}

void ActionManager::mouseCallback(GLFWwindow* window, double xpos, double ypos) {
	void* ptr = glfwGetWindowUserPointer(window);
	if (!ptr) {
		return;
	}

	auto* data = static_cast<MouseCallbackData*>(ptr);
	ActionManager* action_manager = data->action_manager_ptr;
	Camera* camera = data->camera_ptr;

	if (data->imgui_ptr) {
		data->imgui_ptr(window, xpos, ypos);
	}
	if (action_manager && camera) {
		action_manager->onMouseMove(window, xpos, ypos, camera);
	}
}

void ActionManager::onMouseMove(GLFWwindow* window, double xpos, double ypos, Camera* camera) {
	if (firstMouse) {
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	float offsetX = xpos - lastX;
	float offsetY = lastY - ypos;

	lastX = xpos;
	lastY = ypos;

	const float& sensitivity = camera->getSensitivity();
	offsetX *= sensitivity;
	offsetY *= sensitivity;

	camera->setYaw(camera->getYaw() + offsetX);
	camera->setPitch(camera->getPitch() + offsetY);
}