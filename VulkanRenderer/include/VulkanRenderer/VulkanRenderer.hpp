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

	/**
	@brief Starts the Vulkan renderer
	*/
	void Run();
	/**
	@brief Creates and renders another window
	@param windowTitle Title shown in the window
	@param windowX Size of the x axis (left to right)
	@param windowY Size of the y axix (top to bottom)
	*/
	void AddWindow(const char* windowTitle, uint16_t windowX, uint16_t windowY);
};
