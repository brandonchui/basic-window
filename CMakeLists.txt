cmake_minimum_required(VERSION 3.24)
project(BasicWindow LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(
    DirectX-Headers
    GIT_REPOSITORY https://github.com/microsoft/DirectX-Headers.git
    GIT_TAG        main
)
FetchContent_MakeAvailable(DirectX-Headers)

add_executable(${PROJECT_NAME} WIN32
    src/main.cpp
    src/Window.cpp
    src/App.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE src)

target_link_libraries(${PROJECT_NAME} PRIVATE
    dwmapi
    d3d12
    dxgi
    d3dcompiler
    dxcompiler
    Microsoft::DirectX-Headers
    Microsoft::DirectX-Guids
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
)
