#include <project\input_handling\input_handler.hpp>

std::vector<actions_list> input_handling::inputMapping(GLFWwindow* window) noexcept {
	std::vector<actions_list> input_returns = {};
	if (glfwGetKey(window, btn_close) == GLFW_PRESS) {
		// input_returns.push_back(close); // do possible check before closing
		glfwSetWindowShouldClose(window, true);
	} else if (glfwGetMouseButton(window, btn_looking_around_enabler) == GLFW_PRESS) {
		if (glfwGetKey(window, btn_camera_up) == GLFW_PRESS) {
			input_returns.push_back(camera_up);
		}
		if (glfwGetKey(window, btn_camera_down) == GLFW_PRESS) {
			input_returns.push_back(camera_down);
		}
		if (glfwGetKey(window, btn_camera_left) == GLFW_PRESS) {
			input_returns.push_back(camera_left);
		}
		if (glfwGetKey(window, btn_camera_right) == GLFW_PRESS) {
			input_returns.push_back(camera_right);
		}
		if (glfwGetKey(window, btn_camera_forward) == GLFW_PRESS) {
			input_returns.push_back(camera_forward);
		}
		if (glfwGetKey(window, btn_camera_backward) == GLFW_PRESS) {
			input_returns.push_back(camera_backward);
		}
		input_returns.push_back(camera_rotate);
	}
	return input_returns;
}