#define GLM_ENABLE_EXPERIMENTAL // for any gtx or gtx package
#include <glad/glad.h>

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

#include <memory>

#include "geometry_generation.cpp"
#include "input_handler.hpp"
#include "render_subsystem.hpp"

#include "..\glm-src\glm\gtc\matrix_transform.hpp"
#include "..\glm-src\glm\gtx\string_cast.hpp" //needed for to_string for mat4

GLFWwindow* createWindow(unsigned int SCR_WIDTH, unsigned int SCR_HEIGHT, const char* WND_TITLE) {
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, WND_TITLE, NULL, NULL);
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
	glm::mat4 projection = glm::perspective(
			glm::radians(90.0f), // fov
			16.0f / 9.0f,		 // aspect ratio
			0.1f,				 // near clipping
			100.0f				 // far clipping
	);
	glm::mat4 view = glm::lookAt(
			camera.getCameraPosition(), // position
			glm::vec3(0, 0, 0),			// center
			glm::vec3(0, 1, 0)			// direction
	);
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

void rendering(GLFWwindow* window, Camera camera) {
	int shader_red =
			useShaders("../../include/Shaders/vertex_shader_red.glsl", "../../include/Shaders/fragment_shader.glsl");
	int shader_blue = useShaders(
			"../../include/Shaders/vertex_shader_blue.glsl", "../../include/Shaders/fragment_shader_blue.glsl");

	MeshObject static_mesh(2, 3);
	std::vector<float> vertices_static = static_mesh.getVertecies();
	std::vector<unsigned int> indices_static = static_mesh.getIndices();

	MeshObject mesh_dynamic(100, 100);
	mesh_dynamic.generatePlaneIndices();
	mesh_dynamic.generatePlaneVertecies();
	std::vector<float> vertices_dynamic = mesh_dynamic.getVertecies();
	std::vector<unsigned int> indices_dynamic = mesh_dynamic.getIndices();

	unsigned int VBO, EBO, VAO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices_static.size() * sizeof(float), &vertices_static, GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(
			GL_ELEMENT_ARRAY_BUFFER, indices_static.size() * sizeof(unsigned int), &indices_static, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	unsigned int VBO2, EBO2, VAO2;
	glGenVertexArrays(1, &VAO2);
	glGenBuffers(1, &VBO2);
	glGenBuffers(1, &EBO2);

	glBindVertexArray(VAO2);

	glBindBuffer(GL_ARRAY_BUFFER, VBO2);
	glBufferData(GL_ARRAY_BUFFER, vertices_dynamic.size() * sizeof(float), &vertices_dynamic.front(), GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO2);
	glBufferData(
			GL_ELEMENT_ARRAY_BUFFER, indices_dynamic.size() * sizeof(unsigned int), &indices_dynamic.front(),
			GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	while (!glfwWindowShouldClose(window)) {
		user_interactions input = processInput(window, &camera); // is currently framebased-> bad

		glClear(GL_COLOR_BUFFER_BIT);

		glm::mat4 mvp = mvp_matrix(camera);

		unsigned int matrix_id = glGetUniformLocation(shader_red, "mvp");
		glUniformMatrix4fv(matrix_id, 1, GL_FALSE, &mvp[0][0]);
		glUseProgram(shader_red);
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLE_STRIP, 6, GL_UNSIGNED_INT, 0);

		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		unsigned int matrix_id2 = glGetUniformLocation(shader_blue, "mvp");
		glUniformMatrix4fv(matrix_id2, 1, GL_FALSE, &mvp[0][0]);
		glUseProgram(shader_blue);
		glBindVertexArray(VAO2);
		glDrawElements(GL_TRIANGLES, indices_dynamic.size(), GL_UNSIGNED_INT, 0);

		// glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
}
