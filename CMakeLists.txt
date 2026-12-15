cmake_minimum_required(VERSION 3.16)
project(VGCiosk CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(LV_CONF_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lv_conf.h" CACHE STRING "" FORCE)

set(LV_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(LV_BUILD_DEMOS OFF CACHE BOOL "" FORCE)
set(CONFIG_LV_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CONFIG_LV_BUILD_DEMOS OFF CACHE BOOL "" FORCE)

add_subdirectory(lvgl)

add_executable(vgciosk main.cpp)

file(READ "${LV_CONF_PATH}" LV_CONF_CONTENT)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${LV_CONF_PATH}")
string(REGEX MATCH "(^|\n)[ \t]*#define[ \t]+FORLINUX" IS_FOR_LINUX "${LV_CONF_CONTENT}")


if(IS_FOR_LINUX)
    target_link_libraries(vgciosk PRIVATE lvgl pthread)
else()
if(NOT CMAKE_CROSSCOMPILING)
    find_package(PkgConfig REQUIRED)
        pkg_check_modules(SDL2 REQUIRED sdl2)
        target_include_directories(vgciosk PRIVATE ${SDL2_INCLUDE_DIRS})
        target_link_directories(vgciosk PRIVATE ${SDL2_LIBRARY_DIRS})
        if(WIN32)
            target_link_options(vgciosk PRIVATE -static)
            target_link_libraries(vgciosk PRIVATE lvgl ${SDL2_STATIC_LIBRARIES})
        else()
            target_link_libraries(vgciosk PRIVATE lvgl ${SDL2_LIBRARIES})
        endif()

    endif()
endif()