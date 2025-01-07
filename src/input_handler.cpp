#include <input_handler.hpp>
#include <iostream>
#include <rendering/render_subsystem.hpp>

void moveCameraInput(user_interactions input, Camera* ptr_camera) {
	glm::vec3 camera_offset = glm::vec3(0.0f, 0.0f, 0.0f);
	const float camera_movement_speed = 0.01f;
	// can later be mitiplied with a normalized roation
	const glm::vec3 vector_right = glm::vec3(1.0f, 0.0f, 0.0f);
	const glm::vec3 vector_up = glm::vec3(0.0f, 1.0f, 0.0f);
	const glm::vec3 vector_back = glm::vec3(0.0f, 0.0f, 1.0f);
	if (input == camera_up) {
		camera_offset += vector_up * camera_movement_speed;
	}
	if (input == camera_down) {
		camera_offset += vector_up * -camera_movement_speed;
	}
	if (input == camera_left) {
		camera_offset += vector_right * -camera_movement_speed;
	}
	if (input == camera_right) {
		camera_offset += vector_right * camera_movement_speed;
	}
	if (input == camera_forward) {
		camera_offset += vector_back * -camera_movement_speed;
	}
	if (input == camera_backward) {
		camera_offset += vector_back * camera_movement_speed;
	}
	ptr_camera->moveCamera(camera_offset);
}

user_interactions findingUserInput(GLFWwindow* window, Camera* ptr_camera) {
	user_interactions input_returns = nothing;
	if (glfwGetKey(window, btn_close) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
		input_returns = close;
	} else if (glfwGetMouseButton(window, btn_looking_around_enabler) == GLFW_PRESS) {
		if (glfwGetKey(window, btn_camera_up) == GLFW_PRESS) {
			input_returns = camera_up;
			moveCameraInput(camera_up, ptr_camera);
		}
		if (glfwGetKey(window, btn_camera_down) == GLFW_PRESS) {
			input_returns = camera_down;
			moveCameraInput(camera_down, ptr_camera);
		}
		if (glfwGetKey(window, btn_camera_left) == GLFW_PRESS) {
			input_returns = camera_left;
			moveCameraInput(camera_left, ptr_camera);
		}
		if (glfwGetKey(window, btn_camera_right) == GLFW_PRESS) {
			input_returns = camera_right;
			moveCameraInput(camera_right, ptr_camera);
		}
		if (glfwGetKey(window, btn_camera_forward) == GLFW_PRESS) {
			input_returns = camera_forward;
			moveCameraInput(camera_forward, ptr_camera);
		}
		if (glfwGetKey(window, btn_camera_backward) == GLFW_PRESS) {
			input_returns = camera_backward;
			moveCameraInput(camera_backward, ptr_camera);
		}
	}
	return input_returns;
}

// this function can be used later for more complex input handling, after stuff
// like translations is done
user_interactions processInput(GLFWwindow* window, Camera* ptr_camera) {
	user_interactions input_returns = findingUserInput(window, ptr_camera);
	return input_returns;
}