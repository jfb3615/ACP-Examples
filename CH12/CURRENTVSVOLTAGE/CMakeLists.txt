cmake_minimum_required(VERSION 3.28)
set (target elementCharacteristics)
project(${target} LANGUAGES CXX)

set(CMAKE_BUILD_TYPE Release)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qat                 REQUIRED)
find_package(Circuit             REQUIRED)
find_package(OpenMP              REQUIRED)

set(CMAKE_MACOSX_RPATH 1)
set(CMAKE_BUILD_RPATH "${Qat_DIR}/../..")


file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/currentVsVoltage.cpp")

add_executable(currentVsVoltage ${CMAKE_CURRENT_SOURCE_DIR}/src/currentVsVoltage.cpp )
target_link_libraries(currentVsVoltage PRIVATE Qat::QatPlotWidgets Qat::QatPlotting
  Qat::QatDataModeling Qat::QatDataAnalysis Qat::QatGenericFunctions
  Qt6::Widgets Qt6::Core CIRCUIT::Circuit)

add_executable(voltageVsCurrent ${CMAKE_CURRENT_SOURCE_DIR}/src/voltageVsCurrent.cpp )
target_link_libraries(voltageVsCurrent PRIVATE Qat::QatPlotWidgets Qat::QatPlotting
  Qat::QatDataModeling Qat::QatDataAnalysis Qat::QatGenericFunctions
  Qt6::Widgets Qt6::Core CIRCUIT::Circuit)


add_library (Resistor MODULE  "${CMAKE_CURRENT_SOURCE_DIR}/plugin-src/Resistor.cpp")
install(TARGETS Resistor LIBRARY DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/PLUGINS )

add_library (Capacitor MODULE  "${CMAKE_CURRENT_SOURCE_DIR}/plugin-src/Capacitor.cpp")
install(TARGETS Capacitor LIBRARY DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/PLUGINS )

add_library (Inductor MODULE  "${CMAKE_CURRENT_SOURCE_DIR}/plugin-src/Inductor.cpp")
install(TARGETS Inductor LIBRARY DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/PLUGINS )
