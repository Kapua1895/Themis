#include <VulkanRenderer/VulkanRenderer.hpp>
#include <GLFW/glfw3.h>
#include <stdexcept>
#include <memory>
#include <Utils/Utils.hpp>



VulkanRenderer::VulkanRenderer()
{
	Utils::Verify(glfwInit(), GLFW_TRUE, "[RENDER] [WINDOW] : Failed to initialize GLFW.");
	m_VulkanContext = std::make_unique<VulkanContext>();
}

VulkanRenderer::~VulkanRenderer()
{
	m_Windows.clear();
	m_VulkanContext.reset();
	glfwTerminate();
}

void VulkanRenderer::Run()
{
	Utils::VerifyNot(m_Windows.size(), 0, "[RENDER] [WINDOW] : Please create a new window using AddWindow() before calling Run()");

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

			window->DrawFrame();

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
	m_Windows.emplace_back(std::make_unique<Window>(windowTitle, windowX, windowY, m_VulkanContext->GetVulkanInstance(), *m_VulkanContext));
}