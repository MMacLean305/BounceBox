cmake_minimum_required(VERSION 3.16)

project(BounceBox LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(BounceBox WIN32
    src/main.cpp
    src/window.cpp
    src/movement.cpp
    src/keybind.cpp
)

if(MSVC)
    set_property(TARGET BounceBox PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    )
endif()

target_link_libraries(BounceBox PRIVATE user32)