#pragma once
#include <cstdint>
#include <GLFW/glfw3.h>
#include <string>
#include <memory>

#include "../../src/vk/VulkanSwapchain.hpp"
#include "../../src/vk/VulkanFrames.hpp"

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

	VulkanFrames m_VulkanFrames;

private:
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
	void DrawFrame();

public:
	inline GLFWwindow* GetWindow() const
	{
		return m_Window;
	}
};