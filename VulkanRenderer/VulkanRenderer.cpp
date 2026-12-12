#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include "VulkanRenderer.hpp"



VulkanRenderer::VulkanRenderer(const uint16_t windowX, const uint16_t windowY) : m_WindowSizeX(windowX), m_WindowSizeY(windowY)
{

}

VulkanRenderer::~VulkanRenderer()
{

}

void VulkanRenderer::Run()
{
	InitWindow();
	MainLoop();
	CleanUp();
}

void VulkanRenderer::InitWindow()
{
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

	glfwInit();

	m_Window = glfwCreateWindow(m_WindowSizeX, m_WindowSizeY, "Application", nullptr, nullptr);

}

void VulkanRenderer::MainLoop()
{
	while (!shouldClose && !glfwWindowShouldClose(m_Window))
	{
		glfwSwapBuffers(m_Window);
		glfwPollEvents();
	}
}

void VulkanRenderer::CleanUp()
{
	glfwDestroyWindow(m_Window);
	glfwTerminate();
}