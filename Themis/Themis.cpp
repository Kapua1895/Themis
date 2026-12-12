#include <vulkan/vulkan.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "../VulkanRenderer/VulkanRenderer.hpp"

int main()
{
    VulkanRenderer app = VulkanRenderer(1300, 700);

    app.Run();
    

    return EXIT_SUCCESS;
}
