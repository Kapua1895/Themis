#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include "Application.h"



Application::Application()
{

}

Application::~Application()
{

}

void Application::Run()
{
	InitWindow();
	MainLoop();
	CleanUp();
}

void Application::SetUp(const uint16_t windowX, const uint16_t windowY)
{
	m_WindowSizeX = windowX;
	m_WindowSizeY = windowY;
}

void Application::InitWindow()
{
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

	glfwInit();

	m_Window = glfwCreateWindow(m_WindowSizeX, m_WindowSizeY, "Application", nullptr, nullptr);

}

void Application::MainLoop()
{
	while (!shouldClose && !glfwWindowShouldClose(m_Window))
	{
		glfwSwapBuffers(m_Window);
		glfwPollEvents();
	}
}

void Application::CleanUp()
{
	glfwDestroyWindow(m_Window);
	glfwTerminate();
}