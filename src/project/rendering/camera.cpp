#include "project\rendering\camera.hpp"

void Camera::updateCameraVectors() noexcept {
	glm::vec3 front;
	front.x = cos(glm::radians(this->yaw)) * cos(glm::radians(pitch));
	front.y = sin(glm::radians(this->pitch));
	front.z = sin(glm::radians(this->yaw)) * cos(glm::radians(pitch));
	this->front = glm::normalize(front);

	this->right = glm::normalize(glm::cross(front, this->up));
	this->up = glm::normalize(glm::cross(this->right, front));
}

void Camera::moveCamera(glm::vec3 pos_offset) noexcept { position += pos_offset; }

glm::vec3& Camera::getPosition() noexcept { return position; }
const glm::vec3& Camera::getPosition() const noexcept { return position; }
const float& Camera::getYaw() const noexcept { return yaw; }
const float& Camera::getPitch() const noexcept { return pitch; }
const glm::vec3& Camera::getFront() const { return front; }
const glm::vec3& Camera::getUp() const { return up; }
const glm::vec3& Camera::getRight() const { return right; }
float& Camera::getMovementSpeed() noexcept { return movement_speed; }
float& Camera::getSensitivity() noexcept { return sensitivity; }

void Camera::setYaw(float new_yaw) noexcept { yaw = new_yaw; }
void Camera::setPitch(float new_pitch) noexcept { pitch = new_pitch; }