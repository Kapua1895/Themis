#include "VulkanContext.hpp"
#include <Utils/Utils.hpp>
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
	VkInstanceCreateInfo instanceInfo{};
	instanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	instanceInfo.pApplicationInfo = &applicationInfo;
	instanceInfo.enabledLayerCount = m_ActiveLayerNames.size();
	instanceInfo.ppEnabledLayerNames = m_ActiveLayerNames.data();


}

bool VulkanContext::AddLayer(const std::string& targetLayerName)
{

	uint32_t extensionCount;

	Utils::VerifyVk(vkEnumerateInstanceLayerProperties(&extensionCount, nullptr));

	std::vector<VkLayerProperties> properties(extensionCount);

	Utils::VerifyVk(vkEnumerateInstanceLayerProperties(&extensionCount, properties.data()));

	for (VkLayerProperties property : properties)
	{
		if (property.layerName == targetLayerName && !std::ranges::contains(m_ActiveLayerNames, (const char*)property.layerName))
		{
			m_ActiveLayerNames.push_back(property.layerName);
			return true;
		}
	}

	return false;
}

