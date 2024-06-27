#include <glad/glad.h>

#include "..\build\_deps\glfw-src\include\GLFW\glfw3.h"
#include <input_management.hpp>
#include <iostream>
#include <render_subsystem.hpp>

float generateVertecies() {
	float vertices[] = {-0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f};
	unsigned int VBO;
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	return vertices[8];
}

void compileCheck(unsigned int compiled_shader, char info_log[512]) {
	int compile_success;
	glGetShaderiv(compiled_shader, GL_COMPILE_STATUS, &compile_success);
	if (!compile_success) {
		glGetShaderInfoLog(compiled_shader, 512, NULL, info_log);
		std::cout << "ERROR::SHADER::COMPILATION_FAILED\n" << info_log << std::endl;
	}
}

void programLinkingCheck(unsigned int linked_program, char info_log[512]) {
	int linking_success;
	glGetProgramiv(linked_program, GL_LINK_STATUS, &linking_success);
	if (!linking_success) {
		glGetShaderInfoLog(linked_program, 512, NULL, info_log);
		std::cout << "ERROR::PROGRAMM::LINKING::FAILED\n" << info_log << std::endl;
	}
}

const char* vertexShader() {
	return "#version 330 core\n"
		   "layout (location = 0) in vec3 aPos;\n"
		   "void main()\n"
		   "{\n"
		   "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
		   "}\0";
}

const char* fragmentShader() {
	return "#version 330 core\n"
		   "out vec4 FragColor;\n"
		   "void main() { FragColor = vec4(1.0f, 0.0f, 0.0f, 1.0f); }\n";
}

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
	glfwMakeContextCurrent(window);
	// glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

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

void rendering(GLFWwindow* window, char infoLog[512]) {
	const char* vertexShaderSource = vertexShader();
	const char* fragmentShaderSource = fragmentShader();

	unsigned int vertex_shader;
	vertex_shader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex_shader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertex_shader);

	unsigned int fragment_shader;
	fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragment_shader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragment_shader);

	compileCheck(vertex_shader, infoLog);
	compileCheck(fragment_shader, infoLog);

	unsigned int shader_programm;
	shader_programm = glCreateProgram();
	glAttachShader(shader_programm, vertex_shader);
	glAttachShader(shader_programm, fragment_shader);
	glLinkProgram(shader_programm);
	glDeleteShader(vertex_shader);
	glDeleteShader(fragment_shader);

	programLinkingCheck(shader_programm, infoLog);
	glUseProgram(shader_programm);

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
