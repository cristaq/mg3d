cmake_minimum_required(VERSION 3.16)
project(MG3D VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
)
FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/libigl/libigl-glad.git
    GIT_TAG        09b4969c56779f7ddf8e6176ec1873184aec890f
)
FetchContent_MakeAvailable(glad)

FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG        master
)
FetchContent_MakeAvailable(stb)
message(STATUS "STB DIR: ${stb_SOURCE_DIR}")

# TinyXML2 for XML parsing
FetchContent_Declare(
    tinyxml2
    GIT_REPOSITORY https://github.com/leethomason/tinyxml2.git
    GIT_TAG 10.0.0
)
FetchContent_GetProperties(tinyxml2)
if(NOT tinyxml2_POPULATED)
    FetchContent_Populate(tinyxml2)
    add_library(tinyxml2 STATIC 
        ${tinyxml2_SOURCE_DIR}/tinyxml2.cpp 
        ${tinyxml2_SOURCE_DIR}/tinyxml2.h
    )
    add_library(tinyxml2::tinyxml2 ALIAS tinyxml2)
    target_include_directories(tinyxml2 PUBLIC ${tinyxml2_SOURCE_DIR})
    if(MSVC)
        target_compile_definitions(tinyxml2 PRIVATE _CRT_SECURE_NO_WARNINGS)
    endif()
endif()

# Assimp for model loading
FetchContent_Declare(
    assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG        v5.4.3
)
# Disable Assimp's extra features we don't need
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
set(ASSIMP_NO_EXPORT ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_TINYXML2 OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(assimp)

# Dear ImGui for UI
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.90.1
)
FetchContent_MakeAvailable(imgui)

# ImGui sources
set(IMGUI_SOURCES
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

add_executable(MG3D 
    src/main.cpp 
    src/Core/Window.cpp
    src/Core/Input.cpp
    src/Graphics/Shader.cpp
    src/Graphics/Camera.cpp
    src/Graphics/Texture.cpp
    src/Graphics/Mesh.cpp
    src/Graphics/Model.cpp
    src/Graphics/Material.cpp
    src/Graphics/Frustum.cpp
    src/Scene/SimpleSceneLoader.cpp
    src/Scene/SceneNode.cpp
    src/Scene/SceneLoader.cpp
    ${IMGUI_SOURCES}
)

target_include_directories(MG3D PRIVATE 
    src 
    ${CMAKE_BINARY_DIR}/_deps/stb-src
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)
target_link_libraries(MG3D PRIVATE glfw glad assimp tinyxml2)
target_compile_definitions(MG3D PRIVATE GLFW_INCLUDE_NONE)

# Copy assets to build directory (Target dir)
add_custom_command(TARGET MG3D POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:MG3D>/assets
)

# Copy assets to build root (for running from build/)
add_custom_command(TARGET MG3D POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    ${CMAKE_BINARY_DIR}/assets
)

# Copy shaders to build directory (Target dir)
add_custom_command(TARGET MG3D POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/shaders
    $<TARGET_FILE_DIR:MG3D>/shaders
)

# Copy shaders to build root (for running from build/)
add_custom_command(TARGET MG3D POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/shaders
    ${CMAKE_BINARY_DIR}/shaders
)

# Copy scenes to build directory (Target dir)
add_custom_command(TARGET MG3D POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/scenes
    $<TARGET_FILE_DIR:MG3D>/scenes
)

# Copy scenes to build root (for running from build/)
add_custom_command(TARGET MG3D POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/scenes
    ${CMAKE_BINARY_DIR}/scenes
)
