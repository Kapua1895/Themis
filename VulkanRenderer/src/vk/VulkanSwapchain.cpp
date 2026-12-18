#include "VulkanSwapchain.hpp"
#include <Utils/Utils.hpp>
#include <algorithm>

VulkanSwapchain::VulkanSwapchain(const VkSurfaceKHR surface, VulkanContext& vulkanContext) : m_Surface(surface), m_VulkanContext(vulkanContext)
{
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

	Utils::VerifyVk(vkCreateSwapchainKHR(m_VulkanContext.GetLogicalDevice(), &swapchainCreateInfo, nullptr, &m_Swapchain));
	// Destroy old instance
	if (oldSwapchain != VK_NULL_HANDLE)
	{
		vkDestroySwapchainKHR(m_VulkanContext.GetLogicalDevice(), oldSwapchain, nullptr);
	}

	return true;
}

bool VulkanSwapchain::ValidateSurfaceSupport()
{

	VkBool32 doesSupportSurface = VK_FALSE;
	Utils::VerifyVk(vkGetPhysicalDeviceSurfaceSupportKHR(
		m_VulkanContext.GetPhysicalDevice(),
		static_cast<uint32_t>(m_VulkanContext.GetFamilyIndices().graphicsFamilyIndex),
		m_Surface, &doesSupportSurface
	));

	Utils::Verify(doesSupportSurface, VK_TRUE, "Selected family does not support surface operations.");
	return true;
}


bool VulkanSwapchain::CreateSurfaceProperties()
{
	m_SurfaceProperties = SurfaceProperties{};
	const VkPhysicalDevice device = m_VulkanContext.GetPhysicalDevice();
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
	vkDestroySwapchainKHR(m_VulkanContext.GetLogicalDevice(), m_Swapchain, nullptr);
};