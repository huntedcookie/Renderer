#include "glm/gtc/matrix_transform.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

#include "project/geo_data_manager.hpp"
#include "project/geometry_generation/geometry_generation.hpp"
#include "project/object_manager/object.hpp"
#include "project/rendering/mesh_object.hpp"
#include "project/rendering/render_subsystem.hpp"

glm::mat4 RenderManager::mvp_matrix(const Camera& camera) noexcept {
	constexpr float nearclipping = 0.1f, far_clipping = 100.0f, aspect_ratio = 16.0f / 9.0f;
	glm::mat4 projection = glm::perspective(glm::radians(90.0f), aspect_ratio, nearclipping, far_clipping);
	glm::mat4 view = glm::lookAt(camera.getPosition(), camera.getPosition() + camera.getFront(), camera.getUp());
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

int RenderManager::openGLCreateProgram(
		unsigned int vertex_shader, unsigned int geo_shader, unsigned int fragment_shader, char infoLog[512]) {
	unsigned int program;
	program = glCreateProgram();
	glAttachShader(program, vertex_shader);
	glAttachShader(program, geo_shader);
	glAttachShader(program, fragment_shader);
	glLinkProgram(program);
	glDeleteShader(vertex_shader);
	glDeleteShader(fragment_shader);
	int linking_success;
	glGetProgramiv(program, GL_LINK_STATUS, &linking_success);
	if (!linking_success) {
		glGetProgramInfoLog(program, 512, NULL, infoLog);
		std::cout << "ERROR::PROGRAM::LINKING::FAILED: " << infoLog << std::endl;
		return -1;
	}
	return program;
}

int RenderManager::useShader(const char* v_path, const char* g_path, const char* f_path) {
	char infoLog[512];
	std::string v_shader_code = RenderManager::loadShaderFromFile(v_path);
	std::string G_shader_code = RenderManager::loadShaderFromFile(g_path);
	std::string f_shader_code = RenderManager::loadShaderFromFile(f_path);
	unsigned int vertex_shader = RenderManager::openGLCreateShader(v_shader_code, GL_VERTEX_SHADER, infoLog);
	unsigned int geo_shader = RenderManager::openGLCreateShader(G_shader_code, GL_GEOMETRY_SHADER, infoLog);
	unsigned int fragment_shader = RenderManager::openGLCreateShader(f_shader_code, GL_FRAGMENT_SHADER, infoLog);
	int program = RenderManager::openGLCreateProgram(vertex_shader, geo_shader, fragment_shader, infoLog);

	return program;
}

void RenderManager::rendering(
		const int& program, const glm::mat4& model_view_projection_matrix, const MeshObject& mesh,
		std::optional<RenderMode> render_mode) noexcept {
	RenderMode mode = render_mode.value_or(RenderMode::Triangles);
	glUseProgram(program);
	glBindVertexArray(mesh.getVAO());
	glDrawArrays(modeToGL(mode), 0, mesh.getIndicesRef().size());
}
void RenderManager::renderObject(
		const Object& render_object, const glm::mat4& mvp, const int& program,
		const std::basic_string<char>& object_name, std::optional<RenderMode> render_mode) noexcept {
	switch (render_object.type()) {
	case ObjectType::TriangleObject:
		rendering(program, mvp, render_object.getMeshRef());
		break;
	case ObjectType::LineObject:
		rendering(program, mvp, render_object.getMeshRef(), RenderMode::Lines);
		break;
	default:
		std::cout << "OBJECT NOT RENDERED: " << object_name << " : " << static_cast<int>(render_object.type())
				  << std::endl;
		break;
	}
}
