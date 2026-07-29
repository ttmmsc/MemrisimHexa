cmake_minimum_required(VERSION 3.10)
project(MemriSimHexa LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the type of build." FORCE)
endif()

file(GLOB_RECURSE MEMRISIM_SOURCES
  "${CMAKE_SOURCE_DIR}/src/*.cpp"
)

add_executable(MemriSimHexa ${MEMRISIM_SOURCES})

target_include_directories(MemriSimHexa PRIVATE "${CMAKE_SOURCE_DIR}/src")

if(MSVC)
  target_compile_options(MemriSimHexa PRIVATE /W4 /permissive-)
else()
  target_compile_options(MemriSimHexa PRIVATE -Wall -Wextra -Wpedantic)
endif()
