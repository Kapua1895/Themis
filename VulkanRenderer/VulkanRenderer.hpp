#pragma once
#include <GLFW/glfw3.h>
#include <cstdint> 

class VulkanRenderer
{
private:
	uint16_t m_WindowSizeX, m_WindowSizeY;
	bool shouldClose = false;
	GLFWwindow* m_Window = nullptr;

	/**
	@brief Initializes the main window and catches possible errors
	*/
	void InitWindow();
	/**
	@brief Rendering loop that gets executed each frame
	*/
	void MainLoop();
	/**
	@brief Close the application correctly
	*/
	void CleanUp();

public:
	VulkanRenderer(const uint16_t windowX, const uint16_t windowY);
	~VulkanRenderer();

	/**
	@brief Starts the Vulkan renderer
	*/
	void Run();
};
