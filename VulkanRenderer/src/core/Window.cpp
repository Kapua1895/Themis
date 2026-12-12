#include <VulkanRenderer/Window.hpp>
#include <Utils/Utils.hpp>

void Window::CleanUp()
{
	glfwDestroyWindow(m_Window);
}

Window::Window(const std::string& windowTitle, const uint16_t windowX, const uint16_t windowY) : m_WindowSizeX(windowX), m_WindowSizeY(windowY), m_WindowTitle(windowTitle)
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
}