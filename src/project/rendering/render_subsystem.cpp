#include "..\glm-src\glm\gtc\matrix_transform.hpp"
// #include "..\glm-src\glm\gtx\string_cast.hpp" //needed for to_string for mat4
#include <fstream>
#include <iostream>
#include <sstream>

#include "project\geometry_generation\geometry_generation.hpp"
#include "project\rendering\mesh_object.hpp"
#include <project\geo_data_manager.hpp>
// #include <project\input_handling\input_handler.hpp>
#include <project\rendering\render_subsystem.hpp>

glm::mat4 RenderManager::mvp_matrix(Camera camera) noexcept {
	constexpr float nearclipping = 0.1f, far_clipping = 100.0f, aspect_ratio = 16.0f / 9.0f;
	glm::mat4 projection = glm::perspective(glm::radians(90.0f), aspect_ratio, nearclipping, far_clipping);
	constexpr glm::vec3 center = glm::vec3(0, 0, 0), direction = glm::vec3(0, 1, 0);
	glm::mat4 view = glm::lookAt(camera.getCameraPosition(), center, direction);
	glm::mat4 model = glm::mat4(1.0f);
	glm::mat4 mvp = projection * view * model;

	return mvp;
}

std::string RenderManager::loadShaderFromFile(const char* path) {
	std::string string;
	std::ifstream file(path);
	if (!file.is_open()) {
		std::cout << "ERROR::COULD::NOT::OPEN::SHADER:AT:  " << path << std::endl;
	} else {
		std::stringstream sstr;
		sstr << file.rdbuf();
		string = sstr.str();
		file.close();
	}
	return string;
}

int RenderManager::openGLCreateShader(std::string shader_source, int type, char infoLog[512]) {
	unsigned int shader;
	const char* shader_code = shader_source.c_str();
	shader = glCreateShader(type);
	glShaderSource(shader, 1, &shader_code, NULL);
	glCompileShader(shader);

	int compile_success;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &compile_success);
	if (!compile_success) {
		glGetShaderInfoLog(shader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
		return 0;
	}
	return shader;
}

int RenderManager::openGLCreateProgram(unsigned int vertex_shader, unsigned int fragment_shader, char infoLog[512]) {
	unsigned int programm;
	programm = glCreateProgram();
	glAttachShader(programm, vertex_shader);
	glAttachShader(programm, fragment_shader);
	glLinkProgram(programm);
	glDeleteShader(vertex_shader);
	glDeleteShader(fragment_shader);
	int linking_success;
	glGetProgramiv(programm, GL_LINK_STATUS, &linking_success);
	if (!linking_success) {
		glGetProgramInfoLog(programm, 512, NULL, infoLog);
		std::cout << "ERROR::PROGRAMM::LINKING::FAILED: " << infoLog << std::endl;
		return -1;
	}
	return programm;
}

int RenderManager::useShader(const char* v_path, const char* f_path) {
	char infoLog[512];
	std::string v_shader_code = RenderManager::loadShaderFromFile(v_path);
	std::string f_shader_code = RenderManager::loadShaderFromFile(f_path);
	unsigned int vertex_shader = RenderManager::openGLCreateShader(v_shader_code, GL_VERTEX_SHADER, infoLog);
	unsigned int fragment_shader = RenderManager::openGLCreateShader(f_shader_code, GL_FRAGMENT_SHADER, infoLog);
	int program = RenderManager::openGLCreateProgram(vertex_shader, fragment_shader, infoLog);

	return program;
}

void RenderManager::rendering(int& program, glm::mat4& model_view_projection_matrix, MeshObject& mesh) noexcept {
	glUseProgram(program);
	glBindVertexArray(mesh.getVAO());
	glDrawArrays(GL_LINE_STRIP, 0, mesh.getIndicesRef().size());
	// glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.getEBO());
	// glDrawElements(GL_POINTS, mesh.getIndicesRef().size(), GL_UNSIGNED_INT, 0);
}

unsigned int RenderManager::generateFbo() {
	unsigned int framebuffer;
	glGenFramebuffers(1, &framebuffer);
	glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	return framebuffer;
}

unsigned int RenderManager::generateGlTexture(int width, int height) {
	unsigned int gl_texture;
	glGenTextures(1, &gl_texture);
	glBindTexture(GL_TEXTURE_2D, gl_texture);
	glTexImage2D(GL_TEXTURE_2D, gl_texture, 0, GL_RGB, width, height, GL_RGB, GL_UNSIGNED_BYTE, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINE);
	glBindTexture(GL_TEXTURE_2D, 0);
	return gl_texture;
}

void RenderManager::bindTextureToFbo(unsigned int gl_texture, unsigned int fbo) {
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, gl_texture, 0);
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
		std::cout << "ERROR::FRAMEBUFFER:: Framebuffer is not complete" << std::endl;
	}
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
