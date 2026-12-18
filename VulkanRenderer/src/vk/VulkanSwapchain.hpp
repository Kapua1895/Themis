#pragma once
#include <GLFW/glfw3.h>

#include "VulkanContext.hpp"
class VulkanSwapchain
{
private:
	const VulkanContext& m_VulkanContext;
	VkSurfaceKHR m_Surface;
	VkSwapchainKHR m_Swapchain = VK_NULL_HANDLE;

	GLFWwindow* m_Window;

	struct Devices
	{
		VkPhysicalDevice physicalDevice;
		VkDevice logicalDevice;
	};

	Devices m_Devices;

	// Surface properties
	struct SurfaceProperties {
		VkSurfaceCapabilitiesKHR physicalDeviceCapabilities;
		std::vector<VkSurfaceFormatKHR> physicalDeviceSurfaceFormats;
		std::vector<VkPresentModeKHR> physicalDevicePresentModes;
	};

	SurfaceProperties m_SurfaceProperties;

	std::vector<VkImage> m_SwapchainImages;
	std::vector<VkImageView> m_SwapchainImageViews;
	VkFormat m_ImageFormat;
	VkExtent2D m_ImageExtent;
	VkExtent2D m_CurrentExtent;

private:
	/// <summary>
	/// Updates m_SurfaceProperties and its values to the current configuration
	/// </summary>
	/// <returns></returns>
	bool CreateSurfaceProperties();
	/// <summary>
	/// Determines whether the GPU and its Queues support surfaces
	/// </summary>
    /// Throws an exception if the GPU or family does not support surfaces
	/// <returns>bool if operation succeded</returns>
	bool ValidateSurfaceSupport();
	/// <summary>
	/// Creates a new swapchain and destroys the current one
	/// </summary>
	/// <param name="activateVSync">Activates Vsync if true</param>
	/// <returns></returns>
	bool CreateNewSwapchain(bool activateVSync = false);
	/// <summary>
	/// Destroys every Image related to the given Swapchain and destroys it at the end
	/// </summary>
	/// <param name="swapchain">Swapchain to be destroyed</param>
	/// <returns></returns>
	bool CleanUpSwapchain(VkSwapchainKHR swapchain);
	/// <summary>
	/// Updates m_SwapchainImages
	/// </summary>
	/// <param name="swapchain">Get Images for this Swapchain</param>
	/// <returns></returns>
	bool UpdateSwapchainImages(VkSwapchainKHR swapchain);
	/// <summary>
	/// Generates new ImageViews for the specified Swapchain
	/// </summary>
	/// <param name="swapchain">Generate ImageViews for this Swapchain</param>
	/// <returns></returns>
	bool CreateNewSwapchainImageViews(VkSwapchainKHR swapchain);

public: 
	VulkanSwapchain(const VkSurfaceKHR surface, VulkanContext& vulkanContext, GLFWwindow* window);
	~VulkanSwapchain();
	
};