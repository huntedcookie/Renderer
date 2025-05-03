#include "project/action_manager.hpp"
#include "project/action_handling/camera_actions.hpp"
#include "project/input_handling/input_handler.hpp"

void ActionManager::solveActions(GLFWwindow* window, Camera* ptr_camera) noexcept {
	std::vector<actions_list> actions = input_handling::inputMapping(window);
	for (unsigned int i = 0; i < actions.size(); i++) { // extremely bad
		cam_translation::moveCamera(actions[i], ptr_camera);
	}
}