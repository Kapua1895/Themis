#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include "Application.h"



void Application::Run()
{
	InitWindow();
	MainLoop();
	CleanUp();
}

void Application::InitWindow()
{
	
}

void Application::MainLoop()
{
	while (!shouldClose || !glfwWindowShouldClose(m_Window))
	{

	}
}

void Application::CleanUp()
{

}