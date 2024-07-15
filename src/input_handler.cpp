#include <input_handler.hpp>
#include <render_subsystem.hpp>

void moveCameraInput(user_inputs input, Camera* ptr_camera) {
	glm::vec3 camera_offset = glm::vec3(0.0f, 0.0f, 0.0f);

	if (input == 2) { // would like the name of the interaction instead of a magic number
		camera_offset += glm::vec3(0.0f, 0.02f, 0.0f);
	} else if (input == 3) {
		camera_offset += glm::vec3(0.0f, -0.02f, 0.0f);
	}
	ptr_camera->moveCamera(camera_offset);
}

user_inputs findingUserInput(GLFWwindow* window, Camera* ptr_camera) {
	user_inputs input_returns = nothing;
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
		input_returns = close;
	} else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
		if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
			input_returns = camera_up;
			moveCameraInput(camera_up, ptr_camera);
		}
		if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
			input_returns = camera_down;
			moveCameraInput(camera_down, ptr_camera);
		}
	}
	return input_returns;
}

// this function can be used later for more complex input handling, after stuff
// like translations is done
user_inputs processInput(GLFWwindow* window, Camera* ptr_camera) {
	user_inputs input_returns = findingUserInput(window, ptr_camera);
	return input_returns;
}