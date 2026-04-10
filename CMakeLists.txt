cmake_minimum_required(VERSION 3.21.1)
project(onvif LANGUAGES C CXX)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/official-cpp-sdk/CMakeLists.txt")
    add_subdirectory(official-cpp-sdk)
else()
    message(FATAL_ERROR
        "未找到 official-cpp-sdk/CMakeLists.txt，无法继续配置。"
    )
endif()
