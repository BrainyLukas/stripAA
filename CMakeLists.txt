cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PACKAGE_ROOT_DIR "${CMAKE_SOURCE_DIR}/package/")

set(CMAKE_C_COMPILER "gcc")
set(CMAKE_CXX_COMPILER "g++")
project(stripAA-w_mingw-w_static)

if (WIN32)
    set(PACKAGE_DIR "${PACKAGE_ROOT_DIR}/windows/")
elseif (APPLE)
    set(PACKAGE_DIR "${PACKAGE_ROOT_DIR}/apple/")
elseif(UNIX AND NOT APPLE)
    set(PACKAGE_DIR "${PACKAGE_ROOT_DIR}/linux/")
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PACKAGE_DIR}/package/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PACKAGE_DIR}/package/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PACKAGE_DIR}/package/lib")

add_library(stripAA-mingw-A STATIC src/stripAA-lib.cpp)
set_target_properties(stripAA-mingw-A PROPERTIES OUTPUT_NAME "stripAA-mingw-static")
target_include_directories(stripAA-mingw-A PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")


add_executable(stripAA-mingw-w_static src/stripAA.cpp)
set_target_properties(stripAA-mingw-w_static PROPERTIES OUTPUT_NAME "stripAA")
target_include_directories(stripAA-mingw-w_static PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(stripAA-mingw-w_static PRIVATE 
    stripAA-mingw-A
)