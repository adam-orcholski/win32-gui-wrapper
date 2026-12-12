cmake_minimum_required(VERSION 4.0)
project(notepad_example VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")

find_package(simplegrid GLOBAL CONFIG REQUIRED NO_DEFAULT_PATH PATHS ../../../external/simple_grid)
find_package(scintilla GLOBAL CONFIG REQUIRED NO_DEFAULT_PATH PATHS ../../../external/)
find_package(win32-gui-wrapper CONFIG REQUIRED NO_DEFAULT_PATH PATHS ../../../cmake)

add_executable(notepad ../src/main.cpp)
target_compile_definitions(notepad PUBLIC UNICODE _UNICODE)
target_link_libraries(notepad win32-gui-wrapper)

if (MSVC)
    target_link_options(notepad PRIVATE /MANIFEST:NO)
else()
    target_link_options(notepad PUBLIC "-Wl,-Bstatic")
endif()
