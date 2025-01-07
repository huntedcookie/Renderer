#pragma once

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include "..\glm-src\glm\gtc\matrix_transform.hpp"
#include <iostream>

#include "./camera.hpp"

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