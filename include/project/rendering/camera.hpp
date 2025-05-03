#pragma once
#include "..\glm-src\glm\gtc\matrix_transform.hpp"

class Camera {
private:
	glm::vec3 position;
	glm::vec3 camera_forward; // used later, when the camera does not automatically look at the 0,0,0 coord

public:
	Camera(glm::vec3 initial_position) { this->position = initial_position; }
	glm::vec3& getCameraPosition() noexcept { return position; }
	void setCameraPosition(glm::vec3 new_position) noexcept { position = new_position; }
	void moveCamera(glm::vec3 height_offset) noexcept { position += height_offset; }
};