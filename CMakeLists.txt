cmake_minimum_required(VERSION 3.24)
project(CosmoLib LANGUAGES C CXX)

find_package(OpenGL REQUIRED)

# The Windows SDK includes both Release and Debug static libraries.
set(SFML_STATIC_LIBRARIES ON)
if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND NOT SFML_DIR)
    include(FetchContent)
    FetchContent_Declare(sfml_sdk
        URL https://github.com/SFML/SFML/releases/download/2.6.2/SFML-2.6.2-windows-vc17-64-bit.zip
        URL_HASH SHA256=f5995724604d74d06efe89544315d11ac2d3c2d348854c6be55a7a11fb7ecad8
    )
    FetchContent_MakeAvailable(sfml_sdk)
    set(SFML_DIR "${sfml_sdk_SOURCE_DIR}/lib/cmake/SFML")
endif()
find_package(SFML 2.6 CONFIG REQUIRED COMPONENTS graphics window system)

add_library(cosmo_glew STATIC external/glew/src/glew.c)
target_compile_definitions(cosmo_glew PUBLIC GLEW_STATIC GLEW_NO_GLU)
target_include_directories(cosmo_glew PUBLIC external/glew/include)
target_link_libraries(cosmo_glew PUBLIC OpenGL::GL)

add_executable(CosmoLib
    source/main.cpp
    source/Game.cpp
    source/World.cpp
    source/utils.cpp
    source/Memory/BasePool.cpp
    source/Memory/PoolManager.cpp
    source/Components/CameraComponent.cpp
    source/Components/MeshComponent.cpp
    source/Components/ViewComponent.cpp
    source/EventManager/EventQueue.cpp
    source/EventManager/EventHandler.cpp
    source/EventManager/Events/Event.cpp
    source/Math/Noise/SimplexNoise.cpp
    source/Rendering/GBuffer.cpp
    source/Rendering/Program.cpp
    source/Rendering/Uniform.cpp
    source/Rendering/utils.cpp
    source/Systems/System.cpp
    source/Systems/InputSystem.cpp
    source/Systems/ViewSystem.cpp
    source/Systems/TerrainSpawnerSystem.cpp
    source/Systems/RenderSystem.cpp
)
target_compile_features(CosmoLib PRIVATE cxx_std_14)
target_include_directories(CosmoLib PRIVATE source glm-0.9.9.3 "${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(CosmoLib PRIVATE cosmo_glew sfml-graphics sfml-window sfml-system)
if(MSVC)
    target_compile_options(CosmoLib PRIVATE /MP)
endif()

option(COSMO_VOXEL_TERRAIN "Use the experimental voxel surface instead of the wrapping height map" OFF)
if(COSMO_VOXEL_TERRAIN)
    target_compile_definitions(CosmoLib PRIVATE COSMO_VOXEL_TERRAIN)
    target_sources(CosmoLib PRIVATE source/VoxelProc.cpp source/Math/SurfaceGeneration/Voxels/src/Voxels.cpp)
endif()

set(ASSETS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets")
configure_file(config.h.in CosmoConfig.h @ONLY)

option(BUILD_TESTING "Build the terrain seam check" OFF)
if(BUILD_TESTING)
    enable_testing()
    add_executable(TerrainWrap checks/TerrainWrap.cpp source/Math/Noise/SimplexNoise.cpp)
    target_compile_features(TerrainWrap PRIVATE cxx_std_14)
    target_include_directories(TerrainWrap PRIVATE source)
    add_test(NAME terrain_wrap COMMAND TerrainWrap)
endif()
