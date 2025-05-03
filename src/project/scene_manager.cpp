
#include "project/geometry_generation/geometry_generation.hpp"
#include "project/object_manager.hpp"
#include "project/object_manager/object.hpp"
#include "project/rendering/mesh_object.hpp"
#include <../../../thirdparty\glad\glad\glad.h>

#include <project/scene_manager.hpp>
#include <string>

#include <imgui.h>

#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

#include <iostream>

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
		std::vector<Way>& ways = scene::geo_manager.getWays();
		std::vector<Mesh> street_meshes(geo_generation::geo_data_to_mesh::streetGeneration(
				scene::geo_manager.getNodes(), scene::geo_manager.getWays()));
		std::vector<std::string> street_names = {};
		std::vector<Tags> street_tags = {};
		for (unsigned int index; index < ways.size(); index++) {
			street_names.push_back(ways[index].getName());
			street_tags.push_back(ways[index].getTags());
		}
		scene::object_manager.createObject(street_names, street_meshes, street_tags);
	}

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui::StyleColorsDark();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");

	const char* street_name = "street name not set";
	std::string debug_tags_text;
	int number_streets_to_render = 1;
	auto street_objects = scene::object_manager.getAllObjects();

	const Mesh& plane = geo_generation::plane_generation::generatePlane(3, 5);
	MeshObject plane_object(plane);
	Object object("test", plane_object, {});

	while (!glfwWindowShouldClose(window)) {
		scene::action_manager.solveActions(window, &camera); // is currently framebased-> bad

		glClear(GL_COLOR_BUFFER_BIT);
		glm::mat4 mvp = render_manager.mvp_matrix(camera);

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		ImGui::Begin("Demo window");
		// int index = 0;
		// ImGui::SliderInt("street", &number_streets_to_render, 1, street_objects.size());
		// ImGui::Text(street_name);
		ImGui::End();

		// for (auto& value : street_objects) {
		// 	if (index < number_streets_to_render) {
		// 		// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE_STRIP);
		// 		unsigned int matrix_id = glGetUniformLocation(
		// 				shader_blue_program, "mvp"); // needs to be redone when an object manager exists
		// 		unsigned int debug_highlight = glGetUniformLocation(
		// 				shader_blue_program, "debug_highlight"); // needs to be redone when an object manager exists
		// 		glUniformMatrix4fv(
		// 				matrix_id, 1, GL_FALSE, &mvp[0][0]); // needs to be redone when an object manager exists
		// 		int is_highlight = std::clamp(index - number_streets_to_render + 1, 0, 1);
		// 		glUniform1i(debug_highlight, is_highlight);
		// 		render_manager.rendering(shader_blue_program, mvp, value.second.getMeshRef());
		// 		index++;
		// 		Tags object_tags = value.second.getTags();
		// 		auto test = object_tags["name"] + "\n" +
		// 					object_tags["sidewalk"]; // should be done by a generic function in it's own namespace
		// 		street_name = test.c_str();
		// 	} else {
		// 		break;
		// 	}
		// }

		unsigned int matrix_id = glGetUniformLocation(shader_red_program, "mvp");
		glUniformMatrix4fv(matrix_id, 1, GL_FALSE, &mvp[0][0]);
		render_manager.rendering(shader_red_program, mvp, object.getMeshRef());

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
}