#pragma once

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include "..\glm-src\glm\gtc\matrix_transform.hpp"
#include "render_subsystem.hpp"
#include <iostream>

enum user_inputs { nothing, close, camera_up, camera_down };

user_inputs findingUserInput(GLFWwindow* window, Camera* camera);
user_inputs processInput(GLFWwindow* window, Camera* camera);
void moveCameraInput(user_inputs input, Camera* camera);
