#include <project/action_handling/camera_actions.hpp>

void cam_translation::moveCamera(actions_list input, Camera* ptr_camera) noexcept {
	glm::vec3 camera_offset = glm::vec3(0.0f, 0.0f, 0.0f);
	float camera_movement_speed = ptr_camera->getMovementSpeed();

	// can later be mutiplied with a normalized roation
	const glm::vec3 vector_right = ptr_camera->getRight();
	const glm::vec3 vector_up = ptr_camera->getUp();
	const glm::vec3 vector_front = ptr_camera->getFront();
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
		camera_offset += vector_front * camera_movement_speed;
	}
	if (input == camera_backward) {
		camera_offset += vector_front * -camera_movement_speed;
	}
	ptr_camera->moveCamera(camera_offset);
}
