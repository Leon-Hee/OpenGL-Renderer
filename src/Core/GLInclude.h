#pragma once

#ifdef __APPLE__

    #define PLATFORM_MACOS

    #include <OpenGL/gl3.h>
    #include "../../library/glfw-3.5.1.bin.MACOS/include/GLFW/glfw3.h"

#elif defined(_WIN32)

    #define PLATFORM_WINDOWS

    #include "../../library/glad/include/glad/gl.h"
    #include "../../library/glfw-3.5.1.bin.WIN64/include/GLFW/glfw3.h"

#endif

#define GLM_ENABLE_EXPERIMENTAL

#include "../../library/glm/glm/glm.hpp"
#include "../../library/glm/glm/gtx/string_cast.hpp"
#include "../../library/glm/glm/gtc/type_ptr.hpp"
#include "../../library/glm/glm/gtc/matrix_transform.hpp"