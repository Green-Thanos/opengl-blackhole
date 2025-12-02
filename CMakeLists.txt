cmake_minimum_required(VERSION 3.15)
project(BlackHoleSimulation VERSION 1.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find required packages
find_package(OpenGL REQUIRED)

# Find GLFW
find_package(glfw3 QUIET)
if(NOT glfw3_FOUND)
    # Try alternative method
    find_path(GLFW3_INCLUDE_DIR GLFW/glfw3.h)
    find_library(GLFW3_LIBRARY glfw)
    if(GLFW3_INCLUDE_DIR AND GLFW3_LIBRARY)
        set(glfw3_FOUND TRUE)
    else()
        message(FATAL_ERROR "GLFW3 not found. Please install libglfw3-dev (Linux) or glfw (macOS)")
    endif()
endif()

# GLM (header-only, download if not present)
if(NOT EXISTS "${CMAKE_SOURCE_DIR}/third_party/glm/glm/glm.hpp")
    message(STATUS "GLM not found. Cloning...")
    execute_process(
        COMMAND git clone --depth 1 https://github.com/g-truc/glm.git third_party/glm
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        RESULT_VARIABLE GIT_RESULT
    )
    if(NOT GIT_RESULT EQUAL "0")
        message(WARNING "Failed to clone GLM. Please clone manually: git clone https://github.com/g-truc/glm.git third_party/glm")
    endif()
endif()

# GLAD (check if files exist)
if(NOT EXISTS "${CMAKE_SOURCE_DIR}/include/glad/glad.h")
    message(WARNING "GLAD not found. Please download from https://glad.dav1d.de/")
    message(WARNING "Select: Version: OpenGL 3.3, Profile: Core, Generate: C/C++")
    message(WARNING "Extract glad/glad.h to include/glad/ and src/glad.c to src/")
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/third_party/glm)
if(EXISTS "${CMAKE_SOURCE_DIR}/include/glad")
    include_directories(${CMAKE_SOURCE_DIR}/include/glad)
endif()

# Source files (include GLAD loader)
set(SOURCES
    src/main.cpp
    src/BlackHole.cpp
    src/RayTracer.cpp
    src/Renderer.cpp
    src/Camera.cpp
    src/Shader.cpp
    src/glad.c
)

# Header files
set(HEADERS
    include/BlackHole.h
    include/RayTracer.h
    include/Renderer.h
    include/Camera.h
    include/Shader.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(${PROJECT_NAME}
    OpenGL::GL
)

# Link GLFW
if(glfw3_FOUND)
    if(TARGET glfw)
        target_link_libraries(${PROJECT_NAME} glfw)
    else()
        target_link_libraries(${PROJECT_NAME} ${GLFW3_LIBRARY})
        target_include_directories(${PROJECT_NAME} PRIVATE ${GLFW3_INCLUDE_DIR})
    endif()
endif()

# Compiler-specific options
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -O3)
endif()

# Copy shaders to build directory
file(COPY ${CMAKE_SOURCE_DIR}/shaders DESTINATION ${CMAKE_BINARY_DIR})

# Option to build optimized version
option(BUILD_OPTIMIZED_VERSION "Build optimized ray tracing version" OFF)

if(BUILD_OPTIMIZED_VERSION)
    message(STATUS "Building optimized version with GPU compute shader support")
    
    # Optimized sources
    set(OPTIMIZED_SOURCES
        src_optimized/main_optimized.cpp
        src_optimized/RendererOptimized.cpp
        src/BlackHole.cpp
        src/RayTracer.cpp
        src/Camera.cpp
        src/Shader.cpp
        src/glad.c
    )
    
    # Create optimized executable
    add_executable(${PROJECT_NAME}_Optimized ${OPTIMIZED_SOURCES} ${HEADERS} include/RendererOptimized.h)
    
    # Link libraries
    target_link_libraries(${PROJECT_NAME}_Optimized
        OpenGL::GL
    )
    
    # Link GLFW
    if(glfw3_FOUND)
        if(TARGET glfw)
            target_link_libraries(${PROJECT_NAME}_Optimized glfw)
        else()
            target_link_libraries(${PROJECT_NAME}_Optimized ${GLFW3_LIBRARY})
            target_include_directories(${PROJECT_NAME}_Optimized PRIVATE ${GLFW3_INCLUDE_DIR})
        endif()
    endif()
    
    # Compiler options
    if(MSVC)
        target_compile_options(${PROJECT_NAME}_Optimized PRIVATE /W4)
    else()
        target_compile_options(${PROJECT_NAME}_Optimized PRIVATE -Wall -Wextra -O3 -march=native)
    endif()
    
    # Require OpenGL 4.3+ for compute shaders
    target_compile_definitions(${PROJECT_NAME}_Optimized PRIVATE GL_VERSION_4_3)
endif()

