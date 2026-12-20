#include "VulkanContext.hpp"
#include <Utils/Utils.hpp>
#include <GLFW/glfw3.h>
#include <algorithm>
#include <array>
#include <cstring>
#include <set>

static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
	VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
	VkDebugUtilsMessageTypeFlagsEXT messageType,
	const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
	void* pUserData)
{
	switch (messageSeverity)
	{
	case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
		if (messageType != VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT)
		{
			Utils::Info(std::string("[VULKAN_DEBUG] ") + pCallbackData->pMessage);
		}
		break;
	case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
		Utils::Warn(std::string("[VULKAN_DEBUG] ") + pCallbackData->pMessage);
		break;
	case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
		Utils::Error(std::string("[VULKAN_DEBUG] ") + pCallbackData->pMessage);
		break;
	default:
		break;
	}

	return VK_FALSE;
}

VulkanContext::VulkanContext()
{
	VkApplicationInfo applicationInfo{};
	applicationInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	applicationInfo.pApplicationName = "Themis";
	applicationInfo.pEngineName = "Themis Engine";
	applicationInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	applicationInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
	applicationInfo.apiVersion = VK_API_VERSION_1_3;

	//  Enable validation layer only if we are in Debug mode
#if _DEBUG
	Utils::Verify(AddLayer(m_ValidationLayerName), true);
	Utils::Verify(AddExtension(m_DebugExtensionName), true);

	VkDebugUtilsMessengerCreateInfoEXT debugMessengerInfo{};
	debugMessengerInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
	debugMessengerInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
	debugMessengerInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
	debugMessengerInfo.pfnUserCallback = debugCallback;

#endif

	Utils::Verify(AddGLFWExtensions(), true);

	VkInstanceCreateInfo instanceInfo{};
	instanceInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
#if _DEBUG
	instanceInfo.pNext = &debugMessengerInfo;
#endif
	instanceInfo.pApplicationInfo = &applicationInfo;
	instanceInfo.enabledLayerCount = static_cast<uint32_t>(m_ActiveLayerNames.size());
	instanceInfo.ppEnabledLayerNames = m_ActiveLayerNames.data();
	instanceInfo.enabledExtensionCount = static_cast<uint32_t>(m_ActiveExtensionNames.size());
	instanceInfo.ppEnabledExtensionNames = m_ActiveExtensionNames.data();

	Utils::VerifyVk(vkCreateInstance(&instanceInfo, nullptr, &m_VulkanInstance));

#if _DEBUG
	auto func = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(m_VulkanInstance, "vkCreateDebugUtilsMessengerEXT");
	if (func != nullptr) {
		func(m_VulkanInstance, &debugMessengerInfo, nullptr, &m_DebugMessenger);
	}
	else
	{
		Utils::Warn("Failed to initialize Vulkan Callback function");
	}
#endif

	// Choose physical device
	Utils::Verify(LoadPhysicalDevice(), true);
	// Add device extensions such as VK_KHR_SWAPCHAIN_EXTENSION_NAME
	Utils::Verify(AddDeviceExtensions(), true);
	// Creates info for available queues. Read the docs for more details
	std::vector<VkDeviceQueueCreateInfo> createQueuesInfo = GetAvailableQueuesInfo();


	VkDeviceCreateInfo logicalDeviceInfo{};
	logicalDeviceInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
	logicalDeviceInfo.pQueueCreateInfos = createQueuesInfo.data();
	logicalDeviceInfo.queueCreateInfoCount = static_cast<uint32_t>(createQueuesInfo.size());
	logicalDeviceInfo.enabledLayerCount = 0;
	logicalDeviceInfo.ppEnabledLayerNames = NULL;
	logicalDeviceInfo.ppEnabledExtensionNames = m_ActiveDeviceExtensions.data();
	logicalDeviceInfo.enabledExtensionCount = static_cast<uint32_t>(m_ActiveDeviceExtensions.size());

	// Add dynamic rendering and synchronization feature
	VkPhysicalDeviceVulkan13Features features13{};
	features13.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
	features13.dynamicRendering = VK_TRUE;
	features13.synchronization2 = VK_TRUE;
	logicalDeviceInfo.pNext = &features13;
	
	Utils::VerifyVk(vkCreateDevice(m_PhysicalDevice, &logicalDeviceInfo, nullptr, &m_LogicalDevice));

	// Get queues
	m_Queues = Queues{};
	vkGetDeviceQueue(m_LogicalDevice, m_FamilyIndices.graphicsFamilyIndex, 0, &m_Queues.graphicsQueue);
	vkGetDeviceQueue(m_LogicalDevice, m_FamilyIndices.computeFamilyIndex, 0, &m_Queues.computeQueue);
	vkGetDeviceQueue(m_LogicalDevice, m_FamilyIndices.transferFamilyIndex, 0, &m_Queues.transferQueue);

	// Verify that each queue does exist
	if (m_Queues.graphicsQueue == VK_NULL_HANDLE || m_Queues.computeQueue == VK_NULL_HANDLE || m_Queues.transferQueue == VK_NULL_HANDLE)
	{
		throw std::runtime_error("One or more vulkan queues are VK_NULL_HANDLE");
	}

	InitializeCommandPool();

	Utils::Info("Successfully intizialized Vulkan Instance, Physical Device, Logical Device and Queues.");
}



VulkanContext::~VulkanContext()
{
	vkDestroyCommandPool(m_LogicalDevice, m_CommandPool, nullptr);
	vkDestroyDevice(m_LogicalDevice, nullptr);
	
#if _DEBUG
	if (m_DebugMessenger != VK_NULL_HANDLE) {
		auto func = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(m_VulkanInstance, "vkDestroyDebugUtilsMessengerEXT");

		if (func != nullptr) {
			func(m_VulkanInstance, m_DebugMessenger, nullptr);
		}
	}
#endif
	vkDestroyInstance(m_VulkanInstance, nullptr);
}

bool VulkanContext::AddLayer(const std::string& targetLayerName)
{

	uint32_t extensionCount = 0;

	Utils::VerifyVk(vkEnumerateInstanceLayerProperties(&extensionCount, nullptr));

	std::vector<VkLayerProperties> properties(extensionCount);

	Utils::VerifyVk(vkEnumerateInstanceLayerProperties(&extensionCount, properties.data()));

	for (const VkLayerProperties& property : properties)
	{
		if (property.layerName == targetLayerName && !std::ranges::contains(m_ActiveLayerNames, (const char*)property.layerName))
		{
			m_ActiveLayerNames.emplace_back(targetLayerName.c_str());
			return true;
		}
	}

	return false;
}

bool VulkanContext::AddExtension(const std::string& targetExtensionName)
{
	uint32_t extensionCount = 0;

	Utils::VerifyVk(vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr));

	std::vector<VkExtensionProperties> properties(extensionCount);

	Utils::VerifyVk(vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, properties.data()));

	for (const VkExtensionProperties& property : properties)
	{
		if (property.extensionName == targetExtensionName && !std::ranges::contains(m_ActiveExtensionNames, (const char*)property.extensionName))
		{
			m_ActiveExtensionNames.emplace_back(targetExtensionName.c_str());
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

// PHYSICAL DEVICE

bool VulkanContext::LoadPhysicalDevice(const char* deviceName)
{
	uint32_t physicalDevicesCount = 0;
	Utils::VerifyVk(vkEnumeratePhysicalDevices(m_VulkanInstance, &physicalDevicesCount, nullptr));

	std::vector<VkPhysicalDevice> allDevices(physicalDevicesCount);
	Utils::VerifyVk(vkEnumeratePhysicalDevices(m_VulkanInstance, &physicalDevicesCount, allDevices.data()));

	bool foundSuitableDevice = false;
	VkPhysicalDevice bestPhyiscalDevice = VK_NULL_HANDLE;
	uint64_t highestVram = 0;
	for (const VkPhysicalDevice& device : allDevices)
	{
		VkPhysicalDeviceProperties deviceProperties;
		vkGetPhysicalDeviceProperties(device, &deviceProperties);

		VkPhysicalDeviceFeatures deviceFeatures;
		vkGetPhysicalDeviceFeatures(device, &deviceFeatures);

		PhysicalDeviceWrapper wrapper{
			device,
			deviceProperties,
			deviceFeatures
		};

		if (!std::ranges::contains(m_AllAvailablePhysicalDevices, wrapper))
		{
			m_AllAvailablePhysicalDevices.push_back(wrapper);
		}

		// Load default GPU if none is specified
		if (deviceName == nullptr)
		{
			VkPhysicalDeviceMemoryProperties memoryProperties{};

			vkGetPhysicalDeviceMemoryProperties(device, &memoryProperties);

			// Check if the physical device is discret. (Dont check the Vram for integrated GPUs since it is using the Systems RAM)
			if (deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
			{
				// Compare Vram size (usually more vram = better gpu)
				if (memoryProperties.memoryHeaps->size > highestVram)
				{
					highestVram = memoryProperties.memoryHeaps->size;
					bestPhyiscalDevice = device;
					foundSuitableDevice = true;
				}
			}
		}
		else if (strcmp(deviceProperties.deviceName, deviceName) == 0)
		{
			bestPhyiscalDevice = device;
			foundSuitableDevice = true;
		}
	}
	// Fallback for integrated GPUs
	if (!foundSuitableDevice)
	{
		if (allDevices.empty())
		{
			Utils::Error("No Vulkan capable GPUs found");
			return false;
		}

		if (deviceName != nullptr)
		{
			Utils::Error("No device found with name: " + std::string(deviceName));
			return false;
		}
		bestPhyiscalDevice = allDevices[0];
	}

	m_PhysicalDevice = bestPhyiscalDevice;

	// debug 
	for (const PhysicalDeviceWrapper& wrapper : m_AllAvailablePhysicalDevices)
	{
		if (wrapper.physicalDevice == bestPhyiscalDevice)
		{
			Utils::Info(std::string("Selected Physical Device: ") + wrapper.deviceProperties.deviceName);
			break;
		}
	}
	return true;
}

// Logical Device
std::vector<VkDeviceQueueCreateInfo> VulkanContext::GetAvailableQueuesInfo()
{
	uint32_t queueFamilyPropertyCount = 0;
	vkGetPhysicalDeviceQueueFamilyProperties(m_PhysicalDevice, &queueFamilyPropertyCount, nullptr);

	std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyPropertyCount);
	vkGetPhysicalDeviceQueueFamilyProperties(m_PhysicalDevice, &queueFamilyPropertyCount, queueFamilies.data());

	// default values
	FamilyIndices indices{};

	for (int i = 0; i < static_cast<int>(queueFamilyPropertyCount); i++)
	{
		const auto& flags = queueFamilies[i].queueFlags;

		if ((flags & VK_QUEUE_GRAPHICS_BIT) && indices.graphicsFamilyIndex == -1)
		{
			if (glfwGetPhysicalDevicePresentationSupport(m_VulkanInstance, m_PhysicalDevice, i) == GLFW_TRUE)
			{
				indices.graphicsFamilyIndex = i;
			}
		}

		// Try to get a dedicated compute queue
		if ((flags & VK_QUEUE_COMPUTE_BIT) && !(flags & VK_QUEUE_GRAPHICS_BIT) && indices.computeFamilyIndex == -1)
		{
			indices.computeFamilyIndex = i;
		}

		// Try to get a dedicated transfer queue
		if ((flags & VK_QUEUE_TRANSFER_BIT) && !(flags & VK_QUEUE_GRAPHICS_BIT) && !(flags & VK_QUEUE_COMPUTE_BIT) && indices.transferFamilyIndex == -1)
		{
			indices.transferFamilyIndex = i;
		}
	}

	// Fallback
	if (indices.computeFamilyIndex == -1) { indices.computeFamilyIndex = indices.graphicsFamilyIndex; }
	if (indices.transferFamilyIndex == -1) { indices.transferFamilyIndex = indices.graphicsFamilyIndex; }

	Utils::VerifyNot(indices.graphicsFamilyIndex, -1, "No Queue Family supports Graphics");

	// Use a set to filter duplicates
	std::set<int> uniqueFamilies = { indices.graphicsFamilyIndex, indices.computeFamilyIndex, indices.transferFamilyIndex };


	uint32_t maxQueues = 0;
	for (int familyIndex : uniqueFamilies)
	{
		if (queueFamilies[familyIndex].queueCount > maxQueues)
		{
			maxQueues = queueFamilies[familyIndex].queueCount;
		}
	}
	m_QueuePriorities.assign(maxQueues, 1.0f); // Save queuePriorities for future use

	std::vector<VkDeviceQueueCreateInfo> createInfos;
	createInfos.reserve(uniqueFamilies.size());

	for (int familyIndex : uniqueFamilies)
	{
		VkDeviceQueueCreateInfo info{};
		info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
		info.queueFamilyIndex = static_cast<uint32_t>(familyIndex);
		info.queueCount = 1;
		info.pQueuePriorities = m_QueuePriorities.data();

		createInfos.push_back(info);
	}
	m_FamilyIndices = indices;

	return createInfos;
}

bool VulkanContext::AddDeviceExtensions()
{
	uint32_t deviceExtensionCount = 0;
	Utils::VerifyVk(vkEnumerateDeviceExtensionProperties(m_PhysicalDevice, nullptr, &deviceExtensionCount, nullptr));

	std::vector<VkExtensionProperties> deviceExtensions(deviceExtensionCount);
	Utils::VerifyVk(vkEnumerateDeviceExtensionProperties(m_PhysicalDevice, nullptr, &deviceExtensionCount, deviceExtensions.data()));


	for (size_t i=0; i<m_RequiredDeviceExtensionNames.size(); i++)
	{
		bool found = false;

		for (const auto& ext : deviceExtensions)
		{
			if (strcmp(m_RequiredDeviceExtensionNames[i], ext.extensionName) == 0)
			{
				if (!std::ranges::contains(m_ActiveDeviceExtensions, m_RequiredDeviceExtensionNames[i]))
				{
					m_ActiveDeviceExtensions.push_back(m_RequiredDeviceExtensionNames[i]);
				}
				found = true;
				break; 
			}
		}

		if (!found)
		{
			Utils::Warn(std::string("No device extension matches required extension: ") + m_RequiredDeviceExtensionNames[i]);
			return false;
		}
	}

	return true;
}

// Buffer
bool VulkanContext::InitializeCommandPool()
{
	// If already initialized, return true
	if (m_CommandPool != VK_NULL_HANDLE)
	{
		return true;
	}
	VkCommandPoolCreateInfo poolCreateInfo{};
	poolCreateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
	poolCreateInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
	poolCreateInfo.queueFamilyIndex = m_FamilyIndices.graphicsFamilyIndex;

	Utils::VerifyVk(vkCreateCommandPool(m_LogicalDevice, &poolCreateInfo, nullptr, &m_CommandPool));

	if (m_CommandPool == VK_NULL_HANDLE)
	{
		throw std::runtime_error("Error while creating command pool");
		return false;
	}
	return true;
}