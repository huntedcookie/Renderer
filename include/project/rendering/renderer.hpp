#pragma once

// #include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
// #include "./camera.hpp"
#include "../scene_manager.hpp"
#include "./render_subsystem.hpp"

class Renderer {
private:
public:
	Renderer() {}
	~Renderer() {
		// will be used to cleanup, once the renderer closes for what ever reason
		// i.e. removing programs etc
	}
};