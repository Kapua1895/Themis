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

	/// Used to store informations about available GPUs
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
	std::vector<const char*> m_RequiredDeviceExtensionNames= {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
	std::vector<float> m_QueuePriorities;
	std::vector<const char*> m_ActiveDeviceExtensions;

	/// Stores the indices of queue families
	struct FamilyIndices {
		int graphicsFamilyIndex = -1;
		int computeFamilyIndex = -1;
		int transferFamilyIndex = -1;
	};
	FamilyIndices m_FamilyIndices;

	// Queues
	struct Queues {
		VkQueue graphicsQueue = VK_NULL_HANDLE;
		VkQueue computeQueue = VK_NULL_HANDLE;
		VkQueue transferQueue = VK_NULL_HANDLE;
	};
	Queues m_Queues;

	// Buffers
	VkCommandPool m_CommandPool = VK_NULL_HANDLE;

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
	/// <summary>
	/// Loads a phyiscal device and updates m_AllAvailablePhysicalDevices
	/// Auto chooses a device if called without a parameter
	/// </summary>
	/// <param name="deviceName">Must be the exact name of the device</param>
	/// <returns></returns>
	bool LoadPhysicalDevice(const char* deviceName = nullptr);
	/// <summary>
	/// Chooses the queue families and always trys to get 3 different families
	/// Fallback if there are not enough supported families
	/// </summary>
	/// <returns>A vector of VkDeviceQueueCreateInfo containing informations about the chosen queues</returns>
	std::vector<VkDeviceQueueCreateInfo> GetAvailableQueuesInfo();
	/// <summary>
	/// Loads every device extension (declared in m_RequiredDeviceExtensionNames) into m_ActiveDeviceExtensions
	/// </summary>
	/// <returns></returns>
	bool AddDeviceExtensions();
	/// <summary>
	/// Creates the command pool
	/// </summary>
	/// <returns></returns>
	bool InitializeCommandPool();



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
	VkInstance GetVulkanInstance() const { return m_VulkanInstance; }
	VkPhysicalDevice GetPhysicalDevice() const { return m_PhysicalDevice; }
	VkDevice GetLogicalDevice() const { return m_LogicalDevice; }
	FamilyIndices GetFamilyIndices() const { return m_FamilyIndices; }
	Queues GetQueues() const { return m_Queues; }
};