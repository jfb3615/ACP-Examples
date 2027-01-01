cmake_minimum_required(VERSION 3.28)
project(Circuit-Plugins LANGUAGES CXX)

set(CMAKE_BUILD_TYPE Release)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qat                 REQUIRED)
find_package(OpenMP              REQUIRED)

set(CMAKE_MACOSX_RPATH 1)
set(CMAKE_BUILD_RPATH "${Qat_DIR}/../..")



set(PLGLIST Resistor Capacitor Inductor)

foreach(target IN LISTS PLGLIST)
  add_library (${target} MODULE  "${CMAKE_CURRENT_SOURCE_DIR}/${target}.cpp")
  target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/..")	
  target_link_libraries (${target} PRIVATE Circuit) 
#install(TARGETS ${target} LIBRARY DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/PLUGINS )
endforeach()

