#pragma once
#include "..\glm-src\glm\gtc\matrix_transform.hpp"

class Camera {
private:
	glm::vec3 camera_forward; // used later, when the camera does not automatically look at the 0,0,0 coord

public:
	// use ":" to init members in constructot to avoid copy
	/*
		Camera(glm::vec3 initial_position) { position=initial_position; }
		would init position with default constructor of glm::vec3 at first with 0,0,0 and afterwards assign initial_position to it.
	*/
	Camera(glm::vec3 initial_position) : position(initial_position){ }
	void moveCamera(glm::vec3 height_offset) { position += height_offset; }
	
	//can be public, as there is a getter and a setter
	glm::vec3 position;
};