# Versión mínima de CMake necesaria
cmake_minimum_required(VERSION 3.12)
# Nombre del proyecto y C++
project(fpga_placement CXX)

# Usar el estándar C++11
set(CMAKE_CXX_STANDARD 11)
# Fallar si el compilador no soporta C++11
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Usar -std=c++11
set(CMAKE_CXX_EXTENSIONS OFF)
# Generar build/compile_commands.json (editor de texto)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# Usa modo de compilación Release (-O3)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
# Warnings del compilador
add_compile_options(-Wall -Wextra)

# Carpeta include
include_directories(include)

# Guardar en SOURCES todos los .cpp de src/
file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp)
# Crear el ejecutable fpga_place
add_executable(fpga_place ${SOURCES})
