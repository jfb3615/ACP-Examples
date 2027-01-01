cmake_minimum_required(VERSION 3.28)
set (target Circuit )
project(${target} LANGUAGES CXX)

set(CMAKE_BUILD_TYPE Release)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qat                 REQUIRED)

set(CMAKE_MACOSX_RPATH 1)
set(CMAKE_BUILD_RPATH "${Qat_DIR}/../..")


file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(${target} STATIC ${SOURCES})

target_compile_definitions(${target} PRIVATE __abstract= )
target_compile_options (${target} PRIVATE -fPIC) 
target_include_directories (${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")	

target_link_libraries(${target} PRIVATE Qat::QatPlotWidgets Qat::QatPlotting
  Qat::QatDataModeling Qat::QatDataAnalysis Qat::QatGenericFunctions
  Qt6::Widgets Qt6::Core )

add_subdirectory(test)
add_subdirectory(apps)
add_subdirectory(plugin-src)


