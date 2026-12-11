#pragma once

class Application
{
private:
	uint16_t m_WindowSizeX, m_WindowSizeY;
	bool shouldClose = false;
	GLFWwindow* m_Window = nullptr;

public:
	Application();
	~Application();
	void Run();
	void InitWindow();
	void MainLoop();
	void CleanUp();
};
