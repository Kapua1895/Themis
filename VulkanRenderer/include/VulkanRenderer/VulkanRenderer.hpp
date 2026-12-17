#pragma once
#include <GLFW/glfw3.h>
#include <cstdint> 
#include <vector>
#include "Window.hpp"
#include <memory>
#include "../../src/vk/VulkanContext.hpp"

class VulkanRenderer
{
private:
	
	std::vector<std::unique_ptr<Window>> m_Windows{};
	bool shouldTerminate = false;
	
	std::unique_ptr<VulkanContext> m_VulkanContext = nullptr;


private:

	void MainLoop();
	void CleanUp();

public:
	VulkanRenderer();
	~VulkanRenderer();

	/// <summary>
	/// Starts the Vulkan renderer
	/// </summary>
	void Run();
	/// <summary>
	/// Creates and renders another window
	/// </summary>
	/// <param name="windowTitle">Title shown in the window</param>
	/// <param name="windowX">Size of the x axis(left to right)</param>
	/// <param name="windowY">Size of the y axix(top to bottom)</param>
	void AddWindow(const char* windowTitle, uint16_t windowX, uint16_t windowY);
};