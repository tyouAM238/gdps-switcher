cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if ("${CMAKE_SYSTEM_NAME}" STREQUAL "iOS" OR IOS)
	set(CMAKE_OSX_ARCHITECTURES "arm64")
	add_definitions(-DGLES_SILENCE_DEPRECATION)
else()
	set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64")
endif()

project(GDPSSwitcher VERSION 2.1.0)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
)

add_library(${PROJECT_NAME} SHARED ${SOURCES})

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

if (PROJECT_IS_TOP_LEVEL)
    target_compile_definitions(${PROJECT_NAME} PRIVATE GDPSSwitcher_EXPORTS)
endif()

target_include_directories(${PROJECT_NAME} PRIVATE src include)

# ServerAPI is not in the Geode index for this Geode / GD / platform, so it is declared external
# (it still stays a required dependency in mod.json at runtime). Its headers come from the repo:
#   vendor/km7dev.server_api/include/ServerAPIEvents.hpp
if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/vendor/km7dev.server_api")
    target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/vendor")
else()
    message(WARNING "vendor/km7dev.server_api is missing: copy ServerAPI's include/ folder there")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

setup_geode_mod(${PROJECT_NAME} EXTERNALS km7dev.server_api:>=4.1.0)
