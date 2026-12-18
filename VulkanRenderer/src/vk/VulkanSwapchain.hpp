#pragma once

#include "VulkanContext.hpp"
class VulkanSwapchain
{
private:
	const VulkanContext& m_VulkanContext;
	VkSurfaceKHR m_Surface;
	VkSwapchainKHR m_Swapchain = VK_NULL_HANDLE;

	// Surface properties
	struct SurfaceProperties {
		VkSurfaceCapabilitiesKHR physicalDeviceCapabilities;
		std::vector<VkSurfaceFormatKHR> physicalDeviceSurfaceFormats;
		std::vector<VkPresentModeKHR> physicalDevicePresentModes;
	};

	SurfaceProperties m_SurfaceProperties;

private:
	bool CreateSurfaceProperties();
	bool ValidateSurfaceSupport();
	bool CreateNewSwapchain(bool activateVSync = false);

public: 
	VulkanSwapchain(const VkSurfaceKHR surface, VulkanContext& vulkanContext);
	~VulkanSwapchain();
	
};