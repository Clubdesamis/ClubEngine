#include "ce_window.hpp"

#include <stdexcept>

namespace ce
{
	CeWindow::CeWindow(int width, int height, std::string windowName) : width{width}, height{height}, windowName{windowName}
	{
		initWindow();
	}

	CeWindow::~CeWindow()
	{
		glfwDestroyWindow(window);
		glfwTerminate();
	}

	bool CeWindow::shouldClose()
	{
		return glfwWindowShouldClose(window);
	}

	VkExtent2D CeWindow::getExtent()
	{
		return {static_cast<uint32_t>(width), static_cast<uint32_t>(height)};
	}

	bool CeWindow::wasWindowResized()
	{
		return framebufferResized;
	}

	void CeWindow::resetWindowResizeFlag()
	{
		framebufferResized = false;
	}

	void CeWindow::createWindowSurface(VkInstance instance, VkSurfaceKHR* surface)
	{
		if(glfwCreateWindowSurface(instance, window, nullptr, surface) != VK_SUCCESS)
		{
			throw std::runtime_error("Failed to create window surface");
		}
	}

	void CeWindow::framebufferResizeCallback(GLFWwindow* window, int width, int height)
	{
		CeWindow* ceWindow = reinterpret_cast<CeWindow*>(glfwGetWindowUserPointer(window));
		ceWindow->framebufferResized = true;
		ceWindow->width = width;
		ceWindow->height = height;
	}

	void CeWindow::initWindow()
	{
		//Initialise la librairie GLFW (celle qui handle les fenêtres)
		glfwInit();
		//Hint à l'instance de ne pas créer de contexte OpenGL avec la fenêtre (on utilise Vulkan :3)
		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
		//Empêche la window d'être resized, on va le handle nous-même
		glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

		window = glfwCreateWindow(width, height, windowName.c_str(), nullptr, nullptr);
		glfwSetWindowUserPointer(window, this);
		glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);
	}
}