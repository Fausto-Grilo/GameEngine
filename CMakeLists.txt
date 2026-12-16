cmake_minimum_required(VERSION 3.16)
project(GameEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Use FetchContent for GLFW (works cross-platform)
include(FetchContent)

# GLFW
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
)
FetchContent_MakeAvailable(glfw)

# GLM (header-only)
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.1
)
FetchContent_MakeAvailable(glm)

# GLAD - use local generated files
add_library(glad STATIC src/glad/src/glad.c)
target_include_directories(glad PUBLIC src/glad/include)

# Find OpenGL (system library)
find_package(OpenGL REQUIRED)

# Create executable with Engine sources
add_executable(GameEngine
    src/main.cpp
    src/Engine/Scene.cpp
    src/Engine/Window.cpp
    src/Renderer/Shader.cpp
    src/Renderer/Texture.cpp
    src/Renderer/Mesh.cpp
    include/utils/images/stb_image.cpp
)

# Include Engine headers
target_include_directories(GameEngine PUBLIC include ${glm_SOURCE_DIR})

# Link libraries
target_link_libraries(GameEngine PRIVATE
    glfw
    glad
    OpenGL::GL
)

# Windows-specific: link opengl32
if(WIN32)
    target_link_libraries(GameEngine PRIVATE opengl32)
endif()

# Set output directory for easier debugging
set_target_properties(GameEngine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

add_custom_command(TARGET GameEngine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:GameEngine>/assets"
    VERBATIM
)