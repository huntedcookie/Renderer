#pragma once

#include "../glm-src/glm/gtc/matrix_transform.hpp"

#include "../input_handling/input_handler.hpp"
#include "../rendering/camera.hpp"

namespace cam_translation {
	void moveCamera(actions_list input, Camera* ptr_camera) noexcept;
}