cmake_minimum_required(VERSION 3.19)
project(circuitView LANGUAGES CXX)

set (CMAKE_BUILD_TYPE Debug)
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)
find_package(Qat                 REQUIRED)

set(CMAKE_MACOSX_RPATH 1)
set(CMAKE_BUILD_RPATH "${Qat_DIR}/../..")


qt_standard_project_setup()


set(APPLIST circuitView currentVsVoltage voltageVsCurrent)

foreach(target IN LISTS APPLIST)

  qt_add_executable(${target} ${target}.cpp)
  target_include_directories (${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/..")
  target_link_libraries(${target} PRIVATE Qt::Core Qt::Widgets Qat::QatPlotWidgets Circuit )

endforeach()
