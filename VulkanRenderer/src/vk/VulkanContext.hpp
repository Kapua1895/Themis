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
	/// <summary>
	/// Add a layer to Vulkan (before creating the instance)
	/// Filters for duplicates and if they are available
	/// </summary>
	/// <param name="targetLayerName">Layer to be searched for. Example: "VK_LAYER_KHRONOS_validation"</param>
	/// <returns>false if there is no layer available with the given name</returns>
	bool AddLayer(const std::string& targetLayerName);
	/// <summary>
	/// Add an extension to Vulkan (before creating the instance)
	/// Filters for duplicates and if they are available
	/// </summary>
	/// <param name="targetExtensionName">Extension to be searched for. Example: "VK_EXT_debug_utils"</param>
	/// <returns>false if there is no extension available with the given name</returns>
	bool AddExtension(const std::string& targetExtensionName);
	/// <summary>
	/// Calls glfw and asks which VK extensions are needed
	/// Inserts them into m_ActiveExtensionNames
	/// </summary>
	/// <returns>Returns always true</returns>
	bool AddGLFWExtensions();


public:
	/// <summary>
	/// Creating the VulkanInstance and initializes layers and extensions
	/// </summary>
	VulkanContext();
	/// <summary>
	/// Cleans up every created VkInstance in order
	/// </summary>
	~VulkanContext();
	VulkanContext(const VulkanContext&) = delete;
	VulkanContext& operator=(const VulkanContext&) = delete;

};