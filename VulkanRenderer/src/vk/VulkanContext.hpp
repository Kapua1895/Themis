#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include <string>

class VulkanContext
{
private:
	VkInstance m_VulkanInstance = VK_NULL_HANDLE;
	VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;
	std::string m_ValidationLayerName = "VK_LAYER_KHRONOS_validation";
	std::string m_DebugExtensionName = "VK_EXT_debug_utils";
	std::vector<const char*> m_ActiveLayerNames;
	std::vector<const char*> m_ActiveExtensionNames;


private:
	bool AddLayer(const std::string& targetLayerName);
	bool AddExtension(const std::string& targetExtensionName);
	bool AddGLFWExtensions();
	

public:
	VulkanContext();
	~VulkanContext();
	VulkanContext(const VulkanContext&) = delete;
	VulkanContext& operator=(const VulkanContext&) = delete;

};