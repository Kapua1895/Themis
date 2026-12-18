#include "VulkanSwapchain.hpp"
#include <Utils/Utils.hpp>
#include <algorithm>

VulkanSwapchain::VulkanSwapchain(const VkSurfaceKHR surface, VulkanContext& vulkanContext, GLFWwindow* window) : m_Surface(surface), m_VulkanContext(vulkanContext), m_Window(window)
{
	m_Devices = Devices{};
	m_Devices.physicalDevice = vulkanContext.GetPhysicalDevice();
	m_Devices.logicalDevice = vulkanContext.GetLogicalDevice();

	Utils::Verify(ValidateSurfaceSupport(), true);

	Utils::Verify(CreateNewSwapchain(), true);
	
}

bool VulkanSwapchain::CreateNewSwapchain(bool activateVSync)
{
	Utils::Verify(CreateSurfaceProperties(), true);

	VkSwapchainKHR oldSwapchain = nullptr;

	if (m_SurfaceProperties.physicalDeviceSurfaceFormats.empty())
	{
		return false;
	}

	// Handle minimized window
	if (m_SurfaceProperties.physicalDeviceCapabilities.currentExtent.width == 0 || m_SurfaceProperties.physicalDeviceCapabilities.currentExtent.height == 0)
	{
		return false;
	}

	// Verify image count
	uint32_t imageCount = m_SurfaceProperties.physicalDeviceCapabilities.minImageCount + 1;
	if (m_SurfaceProperties.physicalDeviceCapabilities.maxImageCount > 0 && imageCount > m_SurfaceProperties.physicalDeviceCapabilities.maxImageCount)
	{
		imageCount = m_SurfaceProperties.physicalDeviceCapabilities.maxImageCount;
	}

	// Verify theres no current SwapChain instance, if yes destroy it
	if (m_Swapchain != VK_NULL_HANDLE)
	{
		oldSwapchain = m_Swapchain;
	}

	// Verify the required formats are available
	VkSurfaceFormatKHR chosenFormat = m_SurfaceProperties.physicalDeviceSurfaceFormats[0];
	for (const auto& format : m_SurfaceProperties.physicalDeviceSurfaceFormats) {
		if (format.format == VK_FORMAT_B8G8R8A8_SRGB && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
			chosenFormat = format;
			break;
		}
	}
	m_ImageFormat = chosenFormat.format;
	// Set the requested or available present mode
	VkPresentModeKHR chosenMode = VK_PRESENT_MODE_FIFO_KHR;
	if (!activateVSync)
	{
		for (const auto& mode : m_SurfaceProperties.physicalDevicePresentModes)
		{
			if (mode == VK_PRESENT_MODE_MAILBOX_KHR)
			{
				chosenMode = mode;
				break;
			}
			if (mode == VK_PRESENT_MODE_IMMEDIATE_KHR)
			{
				chosenMode = mode;
			}
		}
	}

	m_ImageExtent = m_SurfaceProperties.physicalDeviceCapabilities.currentExtent;
	if (m_ImageExtent.width == UINT32_MAX || m_ImageExtent.height == UINT32_MAX)
	{
		int newWidth = 100;
		int newHeight = 100;
		glfwGetFramebufferSize(m_Window, &newWidth, &newHeight);

		m_ImageExtent.width = static_cast<uint32_t>(newWidth);
		m_ImageExtent.height = static_cast<uint32_t>(newHeight);
	}
	m_CurrentExtent = m_SurfaceProperties.physicalDeviceCapabilities.currentExtent;

	// Create info for swapchain
	VkSwapchainCreateInfoKHR swapchainCreateInfo{};
	swapchainCreateInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
	swapchainCreateInfo.flags = 0;
	swapchainCreateInfo.surface = m_Surface;
	swapchainCreateInfo.minImageCount = imageCount;
	swapchainCreateInfo.imageFormat = chosenFormat.format;
	swapchainCreateInfo.imageColorSpace = chosenFormat.colorSpace;
	swapchainCreateInfo.imageExtent = m_SurfaceProperties.physicalDeviceCapabilities.currentExtent;
	swapchainCreateInfo.imageArrayLayers = 1;
	swapchainCreateInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
	swapchainCreateInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
	swapchainCreateInfo.queueFamilyIndexCount = 0;
	swapchainCreateInfo.pQueueFamilyIndices = nullptr;
	swapchainCreateInfo.preTransform = m_SurfaceProperties.physicalDeviceCapabilities.currentTransform;
	swapchainCreateInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
	// Change to activate VSync
	swapchainCreateInfo.presentMode = chosenMode;
	swapchainCreateInfo.clipped = VK_TRUE;
	swapchainCreateInfo.oldSwapchain = oldSwapchain;

	Utils::VerifyVk(vkCreateSwapchainKHR(m_Devices.logicalDevice, &swapchainCreateInfo, nullptr, &m_Swapchain));
	// Destroy old instance
	if (oldSwapchain != VK_NULL_HANDLE)
	{
		Utils::Verify(CleanUpSwapchain(oldSwapchain), true);
	}

	Utils::Verify(UpdateSwapchainImages(m_Swapchain), true);
	Utils::Verify(CreateNewSwapchainImageViews(m_Swapchain), true);

	Utils::Info("Created new Swapchain with " + std::to_string(m_SwapchainImages.size()) + " images and size " + std::to_string(m_ImageExtent.width) + "x" + std::to_string(m_ImageExtent.height));
	return true;
}

bool VulkanSwapchain::CreateNewSwapchainImageViews(VkSwapchainKHR swapchain)
{
	UpdateSwapchainImages(swapchain);

	std::vector<VkImageView> views;
	views.reserve(m_SwapchainImages.size());
	for (VkImage image : m_SwapchainImages)
	{
		VkImageViewCreateInfo imageViewCreateInfo{};
		imageViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
		imageViewCreateInfo.flags = 0;
		imageViewCreateInfo.image = image;
		imageViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
		imageViewCreateInfo.format = m_ImageFormat;
		imageViewCreateInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
		imageViewCreateInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
		imageViewCreateInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
		imageViewCreateInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
		imageViewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		imageViewCreateInfo.subresourceRange.baseArrayLayer = 0;
		imageViewCreateInfo.subresourceRange.baseMipLevel = 0;
		imageViewCreateInfo.subresourceRange.layerCount = 1;
		imageViewCreateInfo.subresourceRange.levelCount = 1;

		VkImageView view = VK_NULL_HANDLE;
		Utils::VerifyVk(vkCreateImageView(m_Devices.logicalDevice, &imageViewCreateInfo, nullptr, &view));

		if (view == VK_NULL_HANDLE) { throw std::runtime_error("Could not create view"); }
		views.push_back(view);
	}

	m_SwapchainImageViews = views;
	return true;
}

bool VulkanSwapchain::CleanUpSwapchain(VkSwapchainKHR swapchain)
{
	for (const VkImageView& imageView : m_SwapchainImageViews)
	{
		vkDestroyImageView(m_Devices.logicalDevice, imageView, nullptr);
	}
	m_SwapchainImageViews.clear();

	vkDestroySwapchainKHR(m_Devices.logicalDevice, swapchain, nullptr);

	return true;
}

bool VulkanSwapchain::UpdateSwapchainImages(VkSwapchainKHR swapchain)
{
	uint32_t imagesCount = 0;
	Utils::VerifyVk(vkGetSwapchainImagesKHR(m_Devices.logicalDevice, swapchain, &imagesCount, nullptr));
	std::vector<VkImage> images(imagesCount);
	Utils::VerifyVk(vkGetSwapchainImagesKHR(m_Devices.logicalDevice, swapchain, &imagesCount, images.data()));

	m_SwapchainImages = images;

	return true;
}


bool VulkanSwapchain::ValidateSurfaceSupport()
{

	VkBool32 doesSupportSurface = VK_FALSE;
	Utils::VerifyVk(vkGetPhysicalDeviceSurfaceSupportKHR(
		m_Devices.physicalDevice,
		static_cast<uint32_t>(m_VulkanContext.GetFamilyIndices().graphicsFamilyIndex),
		m_Surface, &doesSupportSurface
	));

	if (doesSupportSurface != VK_TRUE)
	{
		throw std::runtime_error("Selected family does not support surface operations.");
	}
	return true;
}


bool VulkanSwapchain::CreateSurfaceProperties()
{
	m_SurfaceProperties = SurfaceProperties{};
	const VkPhysicalDevice device = m_Devices.physicalDevice;
	Utils::VerifyVk(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, m_Surface, &m_SurfaceProperties.physicalDeviceCapabilities));

	uint32_t surfaceFormatCount = 0;
	Utils::VerifyVk(vkGetPhysicalDeviceSurfaceFormatsKHR(device, m_Surface, &surfaceFormatCount, nullptr));
	std::vector<VkSurfaceFormatKHR> surfaceFormats(surfaceFormatCount);
	Utils::VerifyVk(vkGetPhysicalDeviceSurfaceFormatsKHR(device, m_Surface, &surfaceFormatCount, surfaceFormats.data()));
	m_SurfaceProperties.physicalDeviceSurfaceFormats = surfaceFormats;

	uint32_t presentModeCount = 0;
	Utils::VerifyVk(vkGetPhysicalDeviceSurfacePresentModesKHR(device, m_Surface, &presentModeCount, nullptr));
	std::vector<VkPresentModeKHR> presentModes(presentModeCount);
	Utils::VerifyVk(vkGetPhysicalDeviceSurfacePresentModesKHR(device, m_Surface, &presentModeCount, presentModes.data()));
	m_SurfaceProperties.physicalDevicePresentModes = presentModes;

	return true;
}

VulkanSwapchain::~VulkanSwapchain()
{
	Utils::Verify(CleanUpSwapchain(m_Swapchain), true);
};