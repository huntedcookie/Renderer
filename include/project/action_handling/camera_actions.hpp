#pragma once

#include <glm/gtc/matrix_transform.hpp>

#include "project/input_handling/input_handler.hpp"
#include "project/rendering/camera.hpp"

namespace cam_translation {
	void moveCamera(actions_list input, Camera* ptr_camera) noexcept;
}