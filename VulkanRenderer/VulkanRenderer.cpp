#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include "VulkanRenderer.hpp"
#include <stdexcept>
#include "../Utils/include/Utils/Utils.hpp"



VulkanRenderer::VulkanRenderer(const uint16_t windowX, const uint16_t windowY) : m_WindowSizeX(windowX), m_WindowSizeY(windowY)
{

}

VulkanRenderer::~VulkanRenderer()
{
	CleanUp();
}

void VulkanRenderer::Run()
{
	InitWindow();
	MainLoop();
}


void VulkanRenderer::InitWindow()
{

	Utils::Verify(glfwInit(), GLFW_TRUE, "[RENDER] [WINDOW] : Failed to initialize GLFW.");

	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	
	m_Window = glfwCreateWindow(m_WindowSizeX, m_WindowSizeY, "Application", nullptr, nullptr);

	Utils::VerifyNot(m_Window, nullptr, "[RENDER] [WINDOW] : Window instance was nullptr.");

}

void VulkanRenderer::MainLoop()
{
	while (!shouldClose && !glfwWindowShouldClose(m_Window))
	{
		glfwPollEvents();
	}
}

void VulkanRenderer::CleanUp()
{
	glfwDestroyWindow(m_Window);
	glfwTerminate();
}