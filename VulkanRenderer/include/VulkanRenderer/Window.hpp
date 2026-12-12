#pragma once
#include <cstdint>
#include <GLFW/glfw3.h>
#include <string>

class Window
{
private:
	uint16_t m_WindowSizeX, m_WindowSizeY;
	const std::string m_WindowTitle = "";
	GLFWwindow* m_Window = nullptr;

	/**
	@brief Initializes the main window and catches possible errors
	*/
	void InitWindow();
	/**
	@brief Close the application correctly
	*/
	void CleanUp();

public:
	Window(const std::string& windowTitle, const uint16_t windowX, const uint16_t windowY);
	// Prevent copies
	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;

	~Window();

	/**
	@return Returns the GLFWwindow instance of this object
	*/
	inline GLFWwindow* GetWindow() const
	{
		return m_Window;
	}
};