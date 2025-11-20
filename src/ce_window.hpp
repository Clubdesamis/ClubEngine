#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <string>

namespace ce 
{

	class CeWindow
	{
		public:

			CeWindow(int width, int height, std::string name);
			~CeWindow();

			//Suppression du copy constructor et copy operator
			CeWindow(const CeWindow&) = delete;
			CeWindow& operator = (const CeWindow&) = delete; 

			bool shouldClose();
			VkExtent2D getExtent();
			bool wasWindowResized();
			void resetWindowResizeFlag();

			void createWindowSurface(VkInstance instance, VkSurfaceKHR* surface);

		private:
			static void framebufferResizeCallback(GLFWwindow* window, int width, int height);
			void initWindow();

			int width;
			int height;
			bool framebufferResized = false;

			std::string windowName;
			GLFWwindow* window;
			
	};

}