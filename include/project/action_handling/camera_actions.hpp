#pragma once

#include "../glm-src/glm/gtc/matrix_transform.hpp"

#include "../input_handling/input_handler.hpp"
#include "../rendering/camera.hpp"

namespace cam_translation {
	void moveCamera(user_interactions input, Camera* ptr_camera);
}