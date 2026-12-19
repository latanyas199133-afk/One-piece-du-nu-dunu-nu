cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(GrandAdventure VERSION 0.1.0)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(${PROJECT_NAME} SHARED ${SOURCES})

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Set GEODE_SDK to your Geode SDK directory.")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)
setup_geode_mod(${PROJECT_NAME})

# Geode's 2.2081 Android codegen currently adds a Windows-only Cocos
# translation unit to the shared bindings target. It includes
# CCFileUtilsWin32.h, which fails Android compilation due to duplicate
# init() declarations. Keep this platform-specific source out of Android.
if (ANDROID AND TARGET GeodeBindings)
    get_target_property(GEODE_BINDINGS_SOURCES GeodeBindings SOURCES)
    list(FILTER GEODE_BINDINGS_SOURCES EXCLUDE REGEX "CCFileUtilsWin32\\.cpp$")
    set_property(TARGET GeodeBindings PROPERTY SOURCES "${GEODE_BINDINGS_SOURCES}")
endif()
