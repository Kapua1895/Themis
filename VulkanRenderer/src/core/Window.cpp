#include <VulkanRenderer/Window.hpp>
#include <Utils/Utils.hpp>

void Window::CleanUp()
{
	m_SwapchainInstance.reset();
	vkDestroySurfaceKHR(m_VulkanInstance, m_Surface, nullptr);
	glfwDestroyWindow(m_Window);
}

Window::Window(const std::string& windowTitle, const uint16_t windowX, const uint16_t windowY, VkInstance vulkanInstance, VulkanContext& vulkanContext)
	: m_WindowSizeX(windowX), m_WindowSizeY(windowY), m_WindowTitle(windowTitle), m_VulkanInstance(vulkanInstance), m_VulkanContext(vulkanContext)
{
	InitWindow();
}

Window::~Window()
{
	CleanUp();
}

void Window::InitWindow()
{
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

	m_Window = glfwCreateWindow(m_WindowSizeX, m_WindowSizeY, m_WindowTitle.c_str(), nullptr, nullptr);

	Utils::VerifyNot(m_Window, nullptr, "[RENDER] [WINDOW] : Window instance was nullptr.");

	CreateWindowSurface();
	m_SwapchainInstance = std::make_unique<VulkanSwapchain>(m_Surface, m_VulkanContext, m_Window);
	m_VulkanFrames = VulkanFrames();
}

void Window::CreateWindowSurface()
{
	Utils::VerifyVk(glfwCreateWindowSurface(m_VulkanInstance, m_Window, nullptr, &m_Surface));
}

void Window::DrawFrame()
{

}