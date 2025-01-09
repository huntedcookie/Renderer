#include <../../../thirdparty\glad\glad\glad.h>

#include "project/rendering/render_subsystem.hpp"
#include <project\scene_manager.hpp>

GLFWwindow* scene::createWindow(unsigned int scr_width, unsigned int scr_height, const char* wnd_title) {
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
GLFWwindow* scene::init() {
	glfwInit();
	GLFWwindow* window = createWindow(1000, 1000, "Hello World");
	return window;
}

void scene::onScreenRendering(GLFWwindow* window, Camera camera) {
	RenderManager render_manager;
	int shader_red_program = render_manager.useShader(
			"../../include/Shaders/vertex_shader_red.glsl", "../../include/Shaders/fragment_shader.glsl");
	int shader_blue_program = render_manager.useShader(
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

		glm::mat4 mvp = render_manager.mvp_matrix(camera);

		unsigned int matrix_id =
				glGetUniformLocation(shader_blue_program, "mvp"); // needs to be redone when an object manager exists
		glUniformMatrix4fv(matrix_id, 1, GL_FALSE, &mvp[0][0]);	  // needs to be redone when an object manager exists
		render_manager.rendering(shader_blue_program, mvp, terrain_mesh);
		// glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
}