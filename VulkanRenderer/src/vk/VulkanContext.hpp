#pragma once
#include <vulkan/vulkan.hpp>

class VulkanContext
{
private:
	VkInstance m_VulkanInstance = VK_NULL_HANDLE;
	VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;
	std::string m_ValidationLayerName = "VK_LAYER_KHRONOS_validation";
	std::vector<const char*> m_ActiveLayerNames;


private:
	bool AddLayer(const std::string& targetLayerName);

public:
	VulkanContext();
	~VulkanContext();
};