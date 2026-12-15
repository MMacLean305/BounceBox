cmake_minimum_required(VERSION 3.16)

project(DVD_Popup LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(DVD_Popup WIN32
    src/main.cpp
    src/window.cpp
    src/movement.cpp
    src/keybind.cpp
)

target_link_libraries(DVD_Popup PRIVATE user32)