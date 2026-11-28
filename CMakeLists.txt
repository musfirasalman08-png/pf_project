cmake_minimum_required(VERSION 3.28)

project(SFMLWindowsStarter VERSION 1.0.0 LANGUAGES CXX)

# User-overridable settings. Keep the default stable and reproducible.
set(SFML_GIT_TAG "3.1.0" CACHE STRING "SFML 3.x Git tag to build")
set(CMAKE_CXX_STANDARD "17" CACHE STRING "C++ language standard (17, 20 or 23)")
set_property(CACHE CMAKE_CXX_STANDARD PROPERTY STRINGS 17 20 23)
option(BUILD_SHARED_LIBS "Build SFML as shared libraries instead of static libraries" OFF)

if(NOT SFML_GIT_TAG MATCHES "^3\\.")
    message(FATAL_ERROR "The beginner branch supports SFML 3.x only. Requested tag: ${SFML_GIT_TAG}. Use the configurable branch for SFML 2.x.")
endif()

if(CMAKE_CXX_STANDARD LESS 17)
    message(FATAL_ERROR "SFML 3 requires C++17 or newer. Set CMAKE_CXX_STANDARD to 17, 20 or 23.")
endif()

if(NOT CMAKE_CXX_STANDARD MATCHES "^(17|20|23)$")
    message(FATAL_ERROR "This beginner template accepts C++17, C++20 or C++23.")
endif()

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Keep the dependency footprint focused on the Graphics demo.
set(SFML_BUILD_GRAPHICS ON CACHE BOOL "Build SFML Graphics for this demo" FORCE)
set(SFML_BUILD_WINDOW ON CACHE BOOL "Build SFML Window for this demo" FORCE)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "Disable SFML Audio for this starter" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "Disable SFML Network for this starter" FORCE)
set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "Disable SFML examples" FORCE)
set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "Disable SFML test suite" FORCE)
set(SFML_BUILD_DOC OFF CACHE BOOL "Disable SFML documentation generation" FORCE)

include(FetchContent)
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        "${SFML_GIT_TAG}"
    GIT_SHALLOW    TRUE
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

add_executable(SFMLStarter src/main.cpp)
target_link_libraries(SFMLStarter PRIVATE SFML::Graphics)
target_compile_options(SFMLStarter PRIVATE
    "$<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic>"
    "$<$<CXX_COMPILER_ID:MSVC>:/W4>"
)

# When shared libraries are selected, place runtime DLL dependencies next to the EXE.
if(WIN32 AND BUILD_SHARED_LIBS)
    add_custom_command(TARGET SFMLStarter POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:SFMLStarter>
                $<TARGET_FILE_DIR:SFMLStarter>
        COMMAND_EXPAND_LISTS
        VERBATIM
    )
endif()
# Automatically copy Tetris pieces file
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/pieces.txt"
    "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/pieces.txt"
    COPYONLY
)
