#pragma once

#include "./action_handling/camera_actions.hpp"
#include "./input_handling/input_handler.hpp"

class ActionManager {
public:
	void solveActions(GLFWwindow* window, Camera* ptr_camera) noexcept;
};