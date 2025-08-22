#include <iostream>

#include "project/action_handling/camera_actions.hpp"
#include "project/input_handling/input_handler.hpp"

#include "project/action_manager.hpp"

void ActionManager::solveActions(GLFWwindow* window, Camera* ptr_camera) noexcept {
	if (!ptr_camera) {
		return;
	}
	std::vector<actions_list> actions = input_handling::inputMapping(window);
	// extemely bad because it assumes only those actions, a more generic solution would be good
	for (const auto& action : actions) {
		if (action == camera_rotate) {
			ptr_camera->updateCameraVectors();
		} else {
			cam_translation::moveCamera(action, ptr_camera);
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

	const float& sensitivity = camera->getSensitivity();
	const float offsetX = (xpos - lastX) * sensitivity;
	const float offsetY = (lastY - ypos) * sensitivity;

	lastX = xpos;
	lastY = ypos;

	camera->setYaw(camera->getYaw() + offsetX);
	camera->setPitch(camera->getPitch() + offsetY);
}