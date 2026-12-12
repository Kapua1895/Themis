#include "VulkanContext.hpp"
#include <Utils/Utils.hpp>
#include <GLFW/glfw3.h>
#include <algorithm>

VulkanContext::VulkanContext()
{
	VkApplicationInfo applicationInfo{};
	applicationInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	applicationInfo.pApplicationName = "Themis";
	applicationInfo.pEngineName = "Themis Engine";
	applicationInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	applicationInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
	applicationInfo.apiVersion = VK_MAKE_API_VERSION(1, 4, 0, 0);
	//  Enable validation layer only if we are in Debug mode
#if _DEBUG
	Utils::Verify(AddLayer(m_ValidationLayerName), true);
#endif

	Utils::Verify(AddGLFWExtensions(), true);

	VkInstanceCreateInfo instanceInfo{};
	instanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	instanceInfo.pApplicationInfo = &applicationInfo;
	instanceInfo.enabledLayerCount = static_cast<uint32_t>(m_ActiveLayerNames.size());
	instanceInfo.ppEnabledLayerNames = m_ActiveLayerNames.data();
	instanceInfo.enabledExtensionCount = static_cast<uint32_t>(m_ActiveExtensionNames.size());
	instanceInfo.ppEnabledExtensionNames = m_ActiveExtensionNames.data();

	VkResult r = vkCreateInstance(&instanceInfo, nullptr, &m_VulkanInstance);
	//Utils::VerifyVk(vkCreateInstance(&instanceInfo, nullptr, &m_VulkanInstance));

}

VulkanContext::~VulkanContext()
{
	vkDestroyInstance(m_VulkanInstance, nullptr);
}

bool VulkanContext::AddLayer(const std::string& targetLayerName)
{

	uint32_t extensionCount = 0;

	Utils::VerifyVk(vkEnumerateInstanceLayerProperties(&extensionCount, nullptr));

	std::vector<VkLayerProperties> properties(extensionCount);

	Utils::VerifyVk(vkEnumerateInstanceLayerProperties(&extensionCount, properties.data()));

	for (VkLayerProperties property : properties)
	{
		if (property.layerName == targetLayerName && !std::ranges::contains(m_ActiveLayerNames, (const char*)property.layerName))
		{
			m_ActiveLayerNames.emplace_back(property.layerName);
			return true;
		}
	}

	return false;
}

bool VulkanContext::AddGLFWExtensions()
{
	uint32_t glfwExtensionCount = 0;
	const char** resultList = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

	Utils::VerifyNot(glfwExtensionCount, 0);

	m_ActiveExtensionNames.insert(m_ActiveExtensionNames.end(), resultList, resultList + glfwExtensionCount);

	return true;
}


