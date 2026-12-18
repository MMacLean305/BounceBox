cmake_minimum_required(VERSION 3.16)

project(BounceBox LANGUAGES CXX RC)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB BOUNCEBOX_IMAGE_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/images/*"
)
list(SORT BOUNCEBOX_IMAGE_FILES)

set(BOUNCEBOX_IMAGE_RESOURCE_CONTENT "")
set(BOUNCEBOX_IMAGE_COUNT 0)
foreach(IMAGE_FILE IN LISTS BOUNCEBOX_IMAGE_FILES)
    if(IS_DIRECTORY "${IMAGE_FILE}")
        continue()
    endif()

    get_filename_component(IMAGE_EXTENSION "${IMAGE_FILE}" EXT)
    string(TOLOWER "${IMAGE_EXTENSION}" IMAGE_EXTENSION)
    if(IMAGE_EXTENSION MATCHES "^\\.(bmp|gif|jpeg|jpg|png|tif|tiff)$")
        file(TO_NATIVE_PATH "${IMAGE_FILE}" IMAGE_RESOURCE_PATH)
        string(REPLACE "\\" "\\\\" IMAGE_RESOURCE_PATH "${IMAGE_RESOURCE_PATH}")
        math(EXPR IMAGE_RESOURCE_ID "101 + ${BOUNCEBOX_IMAGE_COUNT}")
        string(APPEND BOUNCEBOX_IMAGE_RESOURCE_CONTENT
            "${IMAGE_RESOURCE_ID} RCDATA \"${IMAGE_RESOURCE_PATH}\"\n"
        )
        math(EXPR BOUNCEBOX_IMAGE_COUNT "${BOUNCEBOX_IMAGE_COUNT} + 1")
    endif()
endforeach()

add_executable(BounceBox WIN32
    src/main.cpp
    src/window.cpp
    src/movement.cpp
    src/keybind.cpp
)

target_compile_definitions(BounceBox PRIVATE
    BOUNCEBOX_EMBEDDED_IMAGE_COUNT=${BOUNCEBOX_IMAGE_COUNT}
)

if(BOUNCEBOX_IMAGE_COUNT GREATER 0)
    set(BOUNCEBOX_IMAGE_RESOURCE_FILE "${CMAKE_CURRENT_BINARY_DIR}/embedded_images.rc")
    file(WRITE "${BOUNCEBOX_IMAGE_RESOURCE_FILE}" "${BOUNCEBOX_IMAGE_RESOURCE_CONTENT}")
    target_sources(BounceBox PRIVATE "${BOUNCEBOX_IMAGE_RESOURCE_FILE}")
endif()

if(MSVC)
    set_property(TARGET BounceBox PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    )
endif()
if(MINGW)
    target_link_options(BounceBox PRIVATE -static)
endif()

target_link_libraries(BounceBox PRIVATE user32 gdi32 gdiplus ole32)