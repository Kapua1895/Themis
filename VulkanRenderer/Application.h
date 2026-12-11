#pragma once
#include <GLFW/glfw3.h>
#include <cstdint> 

class Application
{
private:
	uint16_t m_WindowSizeX, m_WindowSizeY;
	bool shouldClose = false;
	GLFWwindow* m_Window;

public:
	Application();
	~Application();
	void Run();
	void InitWindow();
	void MainLoop();
	void CleanUp();
	void SetUp(uint16_t windowX, uint16_t windowY);
};
