#pragma once
#include <vulkan/vulkan.hpp>

class VulkanContext
{
private:
	VkInstance m_VulkanInstance = VK_NULL_HANDLE;
	VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;
	std::string m_ValidationLayerName = "VK_LAYER_KHRONOS_validation";
	std::vector<std::string> m_ActiveLayerNames;
	std::vector<std::string> m_ActiveExtensionNames;


private:
	bool AddLayer(const std::string& targetLayerName);
	bool AddGLFWExtensions();

public:
	VulkanContext();
	~VulkanContext();
};