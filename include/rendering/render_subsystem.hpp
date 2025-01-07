#pragma once

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include "..\glm-src\glm\gtc\matrix_transform.hpp"
#include <array>
#include <iostream>
#include <tuple>
#include <vector>

#include "./camera.hpp"
#include "geometry_generation.hpp"

GLFWwindow* createWindow();
GLFWwindow* initialize();
int openGLCreateShader();
std::string loadShaderFromFile();
int useShader();
unsigned int generateFbo();
unsigned int generateGlTexture();
void bindTextureToFbo();
void rendering();

void onScreenRendering(GLFWwindow* window, Camera camera);

class Renderer {
private:
	Camera camera = Camera(glm::vec3(0.0f, 2.0f, 3.0f));

public:
	Renderer() {
		GLFWwindow* window = initialize();
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		onScreenRendering(window, camera);
	}
	~Renderer() {
		// will be used to cleanup, once the renderer closes for what ever reason
		// i.e. removing programs etc
	}
	Camera getCamera() { return camera; }
};

// class MeshObject {
// private:
// 	unsigned int VBO, VAO, EBO;
// 	Vertecies vertices;
// 	Indices indices;
// 	void generate_RenderingBuffers(Vertecies, Indices);

// public:
// 	MeshObject() {}
// 	void generatePlane(Vertecies* vertex_ptr, Indices* index_ptr, int rows = 1, int colums = 1);
// 	Vertecies getVertecies() { return vertices; }
// 	Indices getIndices() { return indices; }
// 	Vertecies* getVerteciesPtr() { return &vertices; }
// 	Indices* getIndicesPtr() { return &indices; }
// 	void generate_RenderingBuffers();
// 	unsigned int getVAO() { return VAO; };
// };