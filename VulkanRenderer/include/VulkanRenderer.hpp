#pragma once
#include <GLFW/glfw3.h>
#include <cstdint> 
#include <vector>
#include "Window.hpp"
#include <memory>

class VulkanRenderer
{
private:
	
	std::vector<std::unique_ptr<Window>> m_Windows{};
	bool shouldTerminate = false;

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
	void AddWindow(const char* windowTitle, uint16_t windowX, uint16_t windowY);
};
