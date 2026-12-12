#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <VulkanRenderer.hpp>
#include <stdexcept>
#include <memory>
#include <Utils/Utils.hpp>



VulkanRenderer::VulkanRenderer()
{
	Utils::Verify(glfwInit(), GLFW_TRUE, "[RENDER] [WINDOW] : Failed to initialize GLFW.");
}

VulkanRenderer::~VulkanRenderer()
{
	m_Windows.clear();
	glfwTerminate();
}

void VulkanRenderer::Run()
{
	// Fallback if method is called without a window creation before
	
	Utils::VerifyNot(m_Windows.size(), 0, "[RENDER] [WINDOW] : Please create a new window using VulkanRenderer.hpp before calling Run()");

	MainLoop();
	CleanUp();
}

void VulkanRenderer::MainLoop()
{
	while (!m_Windows.empty() && !shouldTerminate)
	{
		glfwPollEvents();

		for (auto it = m_Windows.begin(); it != m_Windows.end(); )
		{
			const auto& window = *it;

			if (glfwWindowShouldClose(window->GetWindow()))
			{
				it = m_Windows.erase(it);
			}
			else
			{
				++it;
			}
		}
	}
}

void VulkanRenderer::CleanUp()
{

}


void VulkanRenderer::AddWindow(const char* windowTitle, uint16_t windowX, uint16_t windowY)
{
	m_Windows.emplace_back(std::make_unique<Window>(windowTitle, windowX, windowY));
}