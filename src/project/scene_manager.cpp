#include "project/geometry_generation/geometry_generation.hpp"
#include <../../../thirdparty\glad\glad\glad.h>

#include <project/scene_manager.hpp>
#include <string>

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

void setUpImgui() { // move to own folder once it is working
	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	// Setup Platform/Renderer bindings
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init(glsl_version);
	// Setup Dear ImGui style
	ImGui::StyleColorsDark();
}

void scene::onScreenRendering(GLFWwindow* window, Camera camera) {
	int shader_red_program = scene::render_manager.useShader(
			"../../include/Shaders/vertex_shader_red.glsl", "../../include/Shaders/fragment_shader.glsl");
	int shader_blue_program = render_manager.useShader(
			"../../include/Shaders/vertex_shader_blue.glsl", "../../include/Shaders/fragment_shader_blue.glsl");
	{
		scene::geo_manager.requestGeoData();
		std::vector<Mesh> street_meshes = geo_generation::geo_data_to_mesh::streetGeneration(
				scene::geo_manager.getNodes(), scene::geo_manager.getWays());
		scene::object_manager.createObject("streets", street_meshes);
	}

	setUpImgui();
	while (!glfwWindowShouldClose(window)) {
		scene::action_manager.solveActions(window, &camera); // is currently framebased-> bad

		glClear(GL_COLOR_BUFFER_BIT);
		glm::mat4 mvp = render_manager.mvp_matrix(camera);

		// feed inputs to dear imgui, start new frame
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		for (auto& value : scene::object_manager.getAllObjects()) {
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			unsigned int matrix_id = glGetUniformLocation(
					shader_blue_program, "mvp");					// needs to be redone when an object manager exists
			glUniformMatrix4fv(matrix_id, 1, GL_FALSE, &mvp[0][0]); // needs to be redone when an object manager exists
			render_manager.rendering(shader_blue_program, mvp, value.second.getMesh());
		}

		// render your GUI
		ImGui::Begin("Demo window");
		ImGui::Button("Hello!");
		ImGui::End();
		// Render dear imgui into screen
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
}