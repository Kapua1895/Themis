#include "VulkanContext.hpp"
#include <Utils/Utils.hpp>
#include <GLFW/glfw3.h>
#include <algorithm>
#include <array>
#include <cstring>
#include <set>

VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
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
			Utils::Info(pCallbackData->pMessage);
		}
		break;
	case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
		Utils::Warn(pCallbackData->pMessage);
		break;
	case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
		Utils::Error(pCallbackData->pMessage);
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
#endif

	// Choose physical device
	Utils::Verify(LoadPhysicalDevice(), true);

	std::vector<VkDeviceQueueCreateInfo> createQueuesInfo = GetAvailableQueuesInfo();
	VkDeviceCreateInfo logicalDeviceInfo{};
	logicalDeviceInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
	logicalDeviceInfo.pQueueCreateInfos = createQueuesInfo.data();
	logicalDeviceInfo.queueCreateInfoCount = static_cast<uint32_t>(createQueuesInfo.size());
	logicalDeviceInfo.enabledLayerCount = 0;
	logicalDeviceInfo.ppEnabledLayerNames = NULL;
	
	Utils::VerifyVk(vkCreateDevice(m_PhysicalDevice, &logicalDeviceInfo, nullptr, &m_LogicalDevice));

	//TODO finish
}



VulkanContext::~VulkanContext()
{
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
			char* copy = new char[VK_MAX_EXTENSION_NAME_SIZE];
			strcpy_s(copy, VK_MAX_EXTENSION_NAME_SIZE, property.layerName);
			m_ActiveLayerNames.emplace_back(copy);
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
			char* copy = new char[VK_MAX_EXTENSION_NAME_SIZE];
			strcpy_s(copy, VK_MAX_EXTENSION_NAME_SIZE, property.extensionName);
			m_ActiveExtensionNames.emplace_back(copy);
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

			// Compare Vram size (usually more vram = better gpu)
			if (memoryProperties.memoryHeaps->size > highestVram)
			{
				highestVram = memoryProperties.memoryHeaps->size;
				// Check if GPU is discrete
				if (deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
				{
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
		else
		{
			return false;
		}
	}
	// Fallback for integrated GPUs
	if (foundSuitableDevice != true)
	{
		if (allDevices.empty() || allDevices[0] == VK_NULL_HANDLE) {
			return false;
		}
		bestPhyiscalDevice = allDevices[0];
		Utils::Info("Selected Physical Device: Integrated GPU.");
	}
	else
	{
		Utils::Info("Selected Physical Device.");
	}
	m_PhysicalDevice = bestPhyiscalDevice;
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
	int computeIndex = -1;
	int graphicsIndex = -1;
	int transferIndex = -1;

	for (int i = 0; i < static_cast<int>(queueFamilyPropertyCount); i++)
	{
		const auto& flags = queueFamilies[i].queueFlags;

		if ((flags & VK_QUEUE_GRAPHICS_BIT) && graphicsIndex == -1)
			graphicsIndex = i;

		// Try to get a dedicated compute queue
		if ((flags & VK_QUEUE_COMPUTE_BIT) && !(flags & VK_QUEUE_GRAPHICS_BIT) && computeIndex == -1)
			computeIndex = i;

		// Try to get a dedicated transfer queue
		if ((flags & VK_QUEUE_TRANSFER_BIT) && !(flags & VK_QUEUE_GRAPHICS_BIT) && !(flags & VK_QUEUE_COMPUTE_BIT) && transferIndex == -1)
			transferIndex = i;
	}

	// Fallback
	if (computeIndex == -1) { computeIndex = graphicsIndex; }
	if (transferIndex == -1) { transferIndex = graphicsIndex; }

	// Use a set to filter duplicates
	std::set<int> uniqueFamilies = { graphicsIndex, computeIndex, transferIndex };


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
		info.queueCount = queueFamilies[familyIndex].queueCount;
		info.pQueuePriorities = m_QueuePriorities.data();

		createInfos.push_back(info);
	}

	return createInfos;
}
