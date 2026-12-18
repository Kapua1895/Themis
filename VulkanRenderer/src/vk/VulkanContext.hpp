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

	// Physical device

	/// <summary>
	/// Used to store informations about available GPUs
	/// </summary>
	struct PhysicalDeviceWrapper {
		VkPhysicalDevice physicalDevice;
		VkPhysicalDeviceProperties deviceProperties;
		VkPhysicalDeviceFeatures deviceFeatures;

		bool operator==(const PhysicalDeviceWrapper& other) const {
			return physicalDevice == other.physicalDevice;
		}
	};

	std::vector<PhysicalDeviceWrapper> m_AllAvailablePhysicalDevices;
	VkPhysicalDevice m_PhysicalDevice = VK_NULL_HANDLE;

	// Logical Device
	VkDevice m_LogicalDevice = VK_NULL_HANDLE;
	std::vector<float> m_QueuePriorities;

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
	bool LoadPhysicalDevice(const char* deviceName = nullptr);
	std::vector<VkDeviceQueueCreateInfo> GetAvailableQueuesInfo();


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

public:

	VkInstance* GetVulkanInstance() { return &m_VulkanInstance; }

};