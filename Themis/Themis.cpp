#include <vulkan/vulkan.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>


#include <VulkanRenderer.hpp>
#include <Utils/Format.hpp>

int main()
{
	VulkanRenderer app{};

	try {
		app.AddWindow("Themis", 1300, 700);
		app.Run();
	}
	catch (const std::exception& e) {
		std::cerr << Utils::Colorize(e.what(), Utils::Color::BrightRed) << std::endl;
		// TODO, create error window, later
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}
