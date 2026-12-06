cmake_minimum_required(VERSION 4.3.0)
project(horizon C CXX)
if(PROJECT_IS_TOP_LEVEL)
    set_property(GLOBAL PROPERTY USE_FOLDERS ON)
endif()
include("${PROJECT_SOURCE_DIR}/cmake/CMakeInit.cmake" REQUIRED)
metadata("horizon" 1 0 0 "alpha.1" "Cross-platform C ABI project for the Application layer of CatalystUI.")
configure("${TARGET_VENDOR}" "${TARGET_SYSTEM}" "${TARGET_ARCHITECTURE}")
define("cmake/CMakeConfig.h" "cmakecfg.h")

# Reuse parent-provided Core targets, or select source or installed consumption.
option(CATALYST_HORIZON_USE_INSTALLED_CORE "Consume an installed catalyst-core package" OFF)
set(CATALYST_CORE_REVISION "v1.0.0-beta.6" CACHE STRING "Core source revision")
if(NOT TARGET Catalyst::catalyst)
    if(CATALYST_HORIZON_USE_INSTALLED_CORE)
        find_package(catalyst-core 1.0.0 EXACT CONFIG REQUIRED GLOBAL)
    else()
        include(FetchContent)
        # An explicitly requested full Core installation needs every module.
        set(CORE_FETCH_OPTIONS EXCLUDE_FROM_ALL)
        if(CATALYST_CORE_INSTALL)
            set(CORE_FETCH_OPTIONS "")
        endif()
        FetchContent_Declare(
            catalyst-core
            GIT_REPOSITORY https://github.com/catalystui/lib-core-c.git
            GIT_TAG "${CATALYST_CORE_REVISION}"
            GIT_SUBMODULES cmake
            ${CORE_FETCH_OPTIONS}
        )
        FetchContent_MakeAvailable(catalyst-core)
    endif()
endif()
if(NOT TARGET Catalyst::catalyst)
    message(FATAL_ERROR "Horizon requires the Core target Catalyst::catalyst.")
endif()

add_library(horapplib_static STATIC)
add_library(horapplib_shared SHARED)
configure_target(
    NAME horapp
    TARGETS horapplib_static horapplib_shared
    SOURCES src/horapplib.cpp src/horapphost.cpp
)
foreach(TARGET_NAME horapplib_static horapplib_shared)
    target_include_directories(${TARGET_NAME} PUBLIC "${PROJECT_SOURCE_DIR}/include")
    target_link_libraries(${TARGET_NAME} PUBLIC Catalyst::catalyst)
endforeach()
target_compile_definitions(horapplib_shared PRIVATE HORAPPLIB_EXPORTS INTERFACE HORAPPLIB_USE_DLL)
add_library(Catalyst::horapp_static ALIAS horapplib_static)
add_library(Catalyst::horapp_shared ALIAS horapplib_shared)

option(CATALYST_HORIZON_BUILD_GLFW_OPENGL "Build the GLFW/OpenGL application adapter" OFF)
option(CATALYST_HORIZON_BUILD_COMPOSITION "Build Horizon's threaded application composition" OFF)
if(CATALYST_HORIZON_BUILD_COMPOSITION OR CATALYST_HORIZON_BUILD_GLFW_OPENGL)
    foreach(KIND static shared)
        if(NOT TARGET Catalyst::cattr_${KIND} OR NOT TARGET Catalyst::catmm_${KIND})
            message(FATAL_ERROR "Enable and provide Core threading and memory targets before adding Horizon composition.")
        endif()
        target_compile_definitions(horapplib_${KIND} PUBLIC HORAPPLIB_COMPOSITION_AVAILABLE=1)
        target_link_libraries(horapplib_${KIND} PRIVATE Catalyst::cattr_${KIND} Catalyst::catmm_${KIND})
    endforeach()
endif()
if(CATALYST_HORIZON_BUILD_GLFW_OPENGL)
    if(NOT (TARGET_PLATFORM_LINUX AND TARGET_ARCHITECTURE STREQUAL "x64") AND NOT (TARGET_PLATFORM_DARWIN AND TARGET_ARCHITECTURE STREQUAL "arm64"))
        message(FATAL_ERROR "The Horizon GLFW/OpenGL application adapter supports Linux x64 and macOS arm64.")
    endif()
    foreach(KIND static shared)
        if(NOT TARGET Catalyst::crywn_glfw3_${KIND} OR NOT TARGET Catalyst::lumgllib_${KIND})
            message(FATAL_ERROR "Enable and provide Crystal GLFW and Lumen OpenGL targets before adding the Horizon adapter.")
        endif()
        target_compile_definitions(horapplib_${KIND} PUBLIC HORAPPLIB_GLFW_OPENGL=1)
        if(TARGET_PLATFORM_DARWIN)
            target_compile_definitions(horapplib_${KIND} PRIVATE HORAPPLIB_SERIALIZE_GLFW_CONTEXT=1)
        endif()
        target_link_libraries(horapplib_${KIND} PUBLIC Catalyst::lumgllib_${KIND} PRIVATE Catalyst::crywn_glfw3_${KIND})
    endforeach()
endif()
