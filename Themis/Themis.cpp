#include <vulkan/vulkan.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "../VulkanRenderer/Application.h"

int main()
{
    Application* app = new Application();

    app->SetUp(1000, 400);
    app->Run();

    return EXIT_SUCCESS;
}
