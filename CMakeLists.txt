cmake_minimum_required(VERSION 3.12)
project(fpga_placement CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
add_compile_options(-Wall -Wextra)

include_directories(include)

# Compila todos los .cpp de src/
file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(fpga_place ${SOURCES})
