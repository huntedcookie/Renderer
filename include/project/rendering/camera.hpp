#pragma once
#include "..\glm-src\glm\gtc\matrix_transform.hpp"
#include <iostream>

class Camera {
private:
	glm::vec3 position;
	glm::vec3 front;
	glm::vec3 up;
	glm::vec3 right;

	float yaw, pitch;
	float sensitivity;

public:
	Camera(glm::vec3 startPosition, glm::vec3 startUp, float startYaw, float startPitch, float startSensitivity)
			: position(startPosition), up(startUp), yaw(startYaw), pitch(startPitch), sensitivity(startSensitivity) {
		updateCameraVectors();
	}

	void updateCameraVectors() {
		// Calculate front vector
		glm::vec3 front;
		front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
		front.y = sin(glm::radians(pitch));
		front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
		this->front = glm::normalize(front);

		// Recalculate right and up vector
		this->right = glm::normalize(glm::cross(front, up));
		this->up = glm::normalize(glm::cross(right, front));
	}

	glm::vec3& getPosition() noexcept { return position; }
	const glm::vec3& getPosition() const noexcept { return position; }
	void moveCamera(glm::vec3 height_offset) noexcept { position += height_offset; }
	float getYaw() noexcept { return yaw; }
	float getPitch() noexcept { return pitch; }
	float setYaw(float new_yaw) noexcept { return yaw = new_yaw; }
	float setPitch(float new_pitch) noexcept { return pitch = new_pitch; }
	const glm::vec3& getFront() const { return front; }
	const glm::vec3& getUp() const { return up; }
	float& getSensitivity() { return sensitivity; }
};