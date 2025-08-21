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
	float sensitivity, movement_speed;

public:
	Camera(glm::vec3 startPosition, glm::vec3 start_up, float start_yaw, float start_pitch, float startSensitivity,
		   float start_movement_speed)
			: position(startPosition), up(start_up), yaw(start_yaw), pitch(start_pitch), sensitivity(startSensitivity),
			  movement_speed(start_movement_speed) {
		updateCameraVectors();
	}

	void updateCameraVectors() noexcept;
	void moveCamera(glm::vec3 pos_offset) noexcept;

	glm::vec3& getPosition() noexcept;
	const glm::vec3& getPosition() const noexcept;
	const float& getYaw() const noexcept;
	const float& getPitch() const noexcept;
	const glm::vec3& getFront() const;
	const glm::vec3& getUp() const;
	const glm::vec3& getRight() const;
	float& getMovementSpeed() noexcept;
	float& getSensitivity() noexcept;

	void setYaw(float new_yaw) noexcept;
	void setPitch(float new_pitch) noexcept;
};