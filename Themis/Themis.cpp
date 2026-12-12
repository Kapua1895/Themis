#include <cstdlib>
#include <iostream>
#include <stdexcept>

#include <VulkanRenderer/VulkanRenderer.hpp>
#include <Utils/Format.hpp>

int main()
{

	try {

		VulkanRenderer app{};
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
