#pragma once

#include "GLFW/glfw3.h"
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include <imgui.h>

class ImGuiManager {
private:
	GLFWwindow* glfw_window_ptr;
	void init(GLFWwindow* window) const noexcept;
	void destroyWindow() const noexcept;

public:
	ImGuiManager(GLFWwindow* window) : glfw_window_ptr(window) { init(glfw_window_ptr); }
	~ImGuiManager() { destroyWindow(); }
	void createFrame() const noexcept;
	void renderContent() const noexcept;
};