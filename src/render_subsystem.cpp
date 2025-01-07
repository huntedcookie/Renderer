#include "geometry_generation.hpp"
#define GLM_ENABLE_EXPERIMENTAL // for any gtx or gtx package
#include <glad/glad.h>

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

#include <memory>

#include "geo_data_handling/geo_data_manager.hpp"
#include "geometry_generation.cpp"
#include "input_handler.hpp"
#include "render_subsystem.hpp"

#include "..\glm-src\glm\gtc\matrix_transform.hpp"
#include "..\glm-src\glm\gtx\string_cast.hpp" //needed for to_string for mat4

GLFWwindow* createWindow(unsigned int scr_width, unsigned int scr_height, const char* wnd_title) {
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(scr_width, scr_height, wnd_title, NULL, NULL);
	if (window == NULL) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		std::exception();
	}
	// glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		std::exception();
	}
	return window;
}
GLFWwindow* initialize() {
	glfwInit();
	GLFWwindow* window = createWindow(1000, 1000, "Hello World");
	return window;
}
glm::mat4 mvp_matrix(Camera camera) {
	constexpr float nearclipping = 0.1f, far_clipping = 100.0f, aspect_ratio = 16.0f / 9.0f;
	glm::mat4 projection = glm::perspective(glm::radians(90.0f), aspect_ratio, nearclipping, far_clipping);
	constexpr glm::vec3 center = glm::vec3(0, 0, 0), direction = glm::vec3(0, 1, 0);
	glm::mat4 view = glm::lookAt(camera.getCameraPosition(), center, direction);
	glm::mat4 model = glm::mat4(1.0f);
	glm::mat4 mvp = projection * view * model;

	return mvp;
}

std::string loadShaderFromFile(const char* path) {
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

int openGLCreateShader(std::string shader_source, int type, char infoLog[512]) {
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

int openGLCreateProgram(unsigned int vertex_shader, unsigned int fragment_shader, char infoLog[512]) {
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

int useShaders(const char* v_path, const char* f_path) {
	char infoLog[512];
	std::string v_shader_code = loadShaderFromFile(v_path);
	std::string f_shader_code = loadShaderFromFile(f_path);
	unsigned int vertex_shader = openGLCreateShader(v_shader_code, GL_VERTEX_SHADER, infoLog);
	unsigned int fragment_shader = openGLCreateShader(f_shader_code, GL_FRAGMENT_SHADER, infoLog);
	int program = openGLCreateProgram(vertex_shader, fragment_shader, infoLog);

	return program;
}

void rendering(int program, glm::mat4 model_view_projection_matrix, MeshObject mesh) {
	glUseProgram(program);
	glBindVertexArray(mesh.getVAO());
	glDrawElements(GL_TRIANGLES, mesh.getIndices().size(), GL_UNSIGNED_INT, 0);
}

unsigned int generateFbo() {
	unsigned int framebuffer;
	glGenFramebuffers(1, &framebuffer);
	glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	return framebuffer;
}

unsigned int generateGlTexture(int width, int height) {
	unsigned int gl_texture;
	glGenTextures(1, &gl_texture);
	glBindTexture(GL_TEXTURE_2D, gl_texture);
	glTexImage2D(GL_TEXTURE_2D, gl_texture, 0, GL_RGB, width, height, GL_RGB, GL_UNSIGNED_BYTE, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINE);
	glBindTexture(GL_TEXTURE_2D, 0);
	return gl_texture;
}

void bindTextureToFbo(unsigned int gl_texture, unsigned int fbo) {
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, gl_texture, 0);
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
		std::cout << "ERROR::FRAMEBUFFER:: Framebuffer is not complete" << std::endl;
	}
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void MeshObject::generate_RenderingBuffers() {
	std::cout << indices.size() << std::endl;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), &vertices.front(), GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices.front(), GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
}

void MeshObject::generatePlane(Vertecies* vertex_ptr, Indices* index_ptr, int rows, int colums) {
	auto [vertecies, indices] = geo_generation::plane_generation::generatePlane(rows, colums);
	vertex_ptr->insert(vertex_ptr->end(), vertecies.begin(), vertecies.end());
	index_ptr->insert(index_ptr->end(), indices.begin(), indices.end());
	vertex_ptr->shrink_to_fit();
	index_ptr->shrink_to_fit();
}

void onScreenRendering(GLFWwindow* window, Camera camera) {
	int shader_red_program =
			useShaders("../../include/Shaders/vertex_shader_red.glsl", "../../include/Shaders/fragment_shader.glsl");
	int shader_blue_program = useShaders(
			"../../include/Shaders/vertex_shader_blue.glsl", "../../include/Shaders/fragment_shader_blue.glsl");

	MeshObject terrain_mesh;
	terrain_mesh.generatePlane(terrain_mesh.getVerteciesPtr(), terrain_mesh.getIndicesPtr(), 10, 10);
	terrain_mesh.generate_RenderingBuffers();

	GeoDataManager geo_manager;
	geo_manager.requestGeoData();

	while (!glfwWindowShouldClose(window)) {
		user_interactions input = processInput(window, &camera); // is currently framebased-> bad

		glClear(GL_COLOR_BUFFER_BIT);
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

		glm::mat4 mvp = mvp_matrix(camera);

		unsigned int matrix_id =
				glGetUniformLocation(shader_blue_program, "mvp"); // needs to be redone when an object manager exists
		glUniformMatrix4fv(matrix_id, 1, GL_FALSE, &mvp[0][0]);	  // needs to be redone when an object manager exists
		rendering(shader_blue_program, mvp, terrain_mesh);
		// glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
}
