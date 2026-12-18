#pragma once
#include <cstdint>
#include <GLFW/glfw3.h>
#include "../../src/vk/VulkanSwapchain.hpp"
#include <string>
#include <memory>

class Window 
{
private:
	uint16_t m_WindowSizeX, m_WindowSizeY;
	const std::string m_WindowTitle = "";
	GLFWwindow* m_Window = nullptr;
	VkSurfaceKHR m_Surface = VK_NULL_HANDLE;
	VkInstance m_VulkanInstance;


	std::unique_ptr<VulkanSwapchain> m_SwapchainInstance;
	VulkanContext& m_VulkanContext;

	/// <summary>
	/// Initializes the main window and catches possible errors
	/// </summary>
	void InitWindow();
	/// <summary>
	/// Close the application correctly
	/// </summary>
	void CleanUp();

	void CreateWindowSurface();

public:
	Window(const std::string& windowTitle, const uint16_t windowX, const uint16_t windowY, VkInstance vulkanInstance, VulkanContext& vulkanContext);
	// Prevent copies
	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;

	~Window();

	/// <summary>
	/// 
	/// </summary>
	/// <returns> Returns the GLFWwindow instance of this object </returns>
	inline GLFWwindow* GetWindow() const
	{
		return m_Window;
	}
};