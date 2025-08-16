#pragma once
#define GLM_ENABLE_EXPERIMENTAL // for any gtx or gtx package
#include <../../../thirdparty/glad/glad/glad.h>

#include "../build/_deps/glfw-src/include/GLFW/glfw3.h"
#include "../glm-src/glm/gtc/matrix_transform.hpp"
#include <iostream>

#include "./camera.hpp"
#include "./mesh_object.hpp"

class RenderManager {
public:
	int openGLCreateShader(std::string shader_source, int type, char infoLog[512]);
	int openGLCreateProgram(unsigned int vertex_shader, unsigned int fragment_shader, char infoLog[512]);
	std::string loadShaderFromFile(const char* path);
	int useShader(const char* v_path, const char* f_path);
	unsigned int generateFbo();
	unsigned int generateGlTexture(int width, int height);
	void bindTextureToFbo(unsigned int gl_texture, unsigned int fbo);
	void rendering(int& program, glm::mat4& model_view_projection_matrix, MeshObject& mesh) noexcept;
	glm::mat4 mvp_matrix(const Camera& camera) noexcept;
};
