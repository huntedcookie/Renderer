
#include "project/geometry_generation/geometry_generation.hpp"
#include <../../../thirdparty\glad\glad\glad.h>

#include <project/scene_manager.hpp>
#include <string>

#include <imgui.h>

#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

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
	int shader_red_program = scene::render_manager.useShader(
			"../../include/Shaders/vertex_shader_red.glsl", "../../include/Shaders/fragment_shader.glsl");
	int shader_blue_program = render_manager.useShader(
			"../../include/Shaders/vertex_shader_blue.glsl", "../../include/Shaders/fragment_shader_blue.glsl");
	{
		scene::geo_manager.requestGeoData();
		std::vector<Mesh> street_meshes (geo_generation::geo_data_to_mesh::streetGeneration(
				scene::geo_manager.getNodes(), scene::geo_manager.getWays())); //use direct init here, to avoid copying the vector
		scene::object_manager.createObject("streets", street_meshes);
	}

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui::StyleColorsDark();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");

	while (!glfwWindowShouldClose(window)) {
		scene::action_manager.solveActions(window, &camera); // is currently framebased-> bad

		glClear(GL_COLOR_BUFFER_BIT);
		glm::mat4 mvp = render_manager.mvp_matrix(camera);

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		for (const auto& value : scene::object_manager.getAllObjects()) {
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			unsigned int matrix_id = glGetUniformLocation(
					shader_blue_program, "mvp");					// needs to be redone when an object manager exists
			glUniformMatrix4fv(matrix_id, 1, GL_FALSE, &mvp[0][0]); // needs to be redone when an object manager exists
			render_manager.rendering(shader_blue_program, mvp, value.second.getMesh());
		}

		ImGui::Begin("Demo window");
		ImGui::Button("Hello!");
		ImGui::End();
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
}