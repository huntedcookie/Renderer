#include <glad/glad.h>

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include <fstream>
#include <input_management.hpp>
#include <iostream>
#include <memory>
#include <render_subsystem.hpp>
#include <sstream>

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
	GLFWwindow* window = createWindow(800, 600, "Hello World");
	return window;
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

float generateVertecies() {
	float vertices[] = {-0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f};
	unsigned int VBO;
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	return vertices[8];
}

unsigned int openGLCreateShader(std::string shader_source, int type, char infoLog[512]) {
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

void openGLCreateProgram(unsigned int vertex_shader, unsigned int fragment_shader, char infoLog[512]) {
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
	} else {
		glUseProgram(programm);
	}
}

void rendering(GLFWwindow* window, char infoLog[512]) {
	std::string vertex_shader_code =
			loadShaderFromFile("../../include/Shaders/vertex_shader.glsl");
	std::string fragment_shader_code =
			loadShaderFromFile("../../include/Shaders/fragment_shader.glsl");
	unsigned int vertex_shader = openGLCreateShader(vertex_shader_code, GL_VERTEX_SHADER, infoLog);
	unsigned int fragment_shader = openGLCreateShader(fragment_shader_code, GL_FRAGMENT_SHADER, infoLog);

	openGLCreateProgram(vertex_shader, fragment_shader, infoLog);

	float vertices[] = {0.5f, 0.5f, 0.0f, 0.5f, -0.5f, 0.0f, -0.5f, -0.5f, 0.0f, -0.5f, 0.5f, 0.0f};
	unsigned int indices[] = {0, 1, 3, 1, 2, 3};

	unsigned int VBO, VAO, EBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	while (!glfwWindowShouldClose(window)) {
		input_management::processInput(window);

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
}
