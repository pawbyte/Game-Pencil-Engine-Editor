# Added by x3ek (https://github.com/x3ek), 2026-12-23

cmake_minimum_required(VERSION 3.16)
project(GamePencilEngineEditor LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(GPE_SDL_VERSION 2 CACHE STRING "Major SDL version to build against (2 or 3)")
set_property(CACHE GPE_SDL_VERSION PROPERTY STRINGS 2 3)
if(NOT GPE_SDL_VERSION MATCHES "^[23]$")
    message(FATAL_ERROR "GPE_SDL_VERSION must be 2 or 3")
endif()

file(GLOB GPE_SOURCES CONFIGURE_DEPENDS
    src/*.cpp
    src/gpe/*.cpp
    src/gpe/internal_libs/*.cpp
    src/gpe_editor/*.cpp
    src/pawgui/*.cpp
    src/sdl${GPE_SDL_VERSION}_module/*.cpp
    src/sdl${GPE_SDL_VERSION}_module/thirdparty/*.cpp
)

add_executable(gpe_editor ${GPE_SOURCES})

if(GPE_SDL_VERSION EQUAL 3)
    # 3.2.12 added whole mouse wheel ticks (SDL_MouseWheelEvent.integer_y)
    find_package(SDL3 3.2.12 REQUIRED CONFIG)
    find_package(SDL3_image REQUIRED CONFIG)
    find_package(SDL3_mixer REQUIRED CONFIG)
    find_package(SDL3_ttf REQUIRED CONFIG)
    target_compile_definitions(gpe_editor PRIVATE GPE_USE_SDL3)
    target_link_libraries(gpe_editor PRIVATE
        SDL3::SDL3 SDL3_image::SDL3_image SDL3_mixer::SDL3_mixer SDL3_ttf::SDL3_ttf)
else()
    find_package(SDL2 REQUIRED)
    find_package(SDL2_image REQUIRED)
    find_package(SDL2_mixer REQUIRED)
    find_package(SDL2_ttf REQUIRED)
    target_link_libraries(gpe_editor PRIVATE
        SDL2::SDL2 SDL2_image::SDL2_image SDL2_mixer::SDL2_mixer SDL2_ttf::SDL2_ttf)
endif()

# The engine looks for its data next to the executable.
foreach(dir resources themes)
    add_custom_command(TARGET gpe_editor POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/${dir} $<TARGET_FILE_DIR:gpe_editor>/${dir})
endforeach()
