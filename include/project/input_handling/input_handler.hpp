#pragma once

// #include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include "..\rendering\renderer.hpp"

#include "../rendering/camera.hpp" //TODO camera logic should not be in the inpout handling

enum user_interactions {
	nothing,
	close,
	camera_up,
	camera_down,
	camera_left,
	camera_right,
	camera_forward,
	camera_backward,
};

enum key_mapping {
	btn_nothing = 0,
	btn_close = GLFW_KEY_ESCAPE,
	btn_looking_around_enabler = GLFW_MOUSE_BUTTON_RIGHT,
	btn_camera_up = GLFW_KEY_Q,
	btn_camera_down = GLFW_KEY_E,
	btn_camera_left = GLFW_KEY_A,
	btn_camera_right = GLFW_KEY_D,
	btn_camera_forward = GLFW_KEY_W,
	btn_camera_backward = GLFW_KEY_S,
};

user_interactions findingUserInput(GLFWwindow* window, Camera* camera);
user_interactions processInput(GLFWwindow* window, Camera* camera);
void moveCameraInput(user_interactions input, Camera* camera);