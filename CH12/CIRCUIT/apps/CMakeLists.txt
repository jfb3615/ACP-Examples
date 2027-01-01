cmake_minimum_required(VERSION 3.19)
project(circuitView LANGUAGES CXX)

set (CMAKE_BUILD_TYPE Debug)
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)
find_package(Qat                 REQUIRED)

set(CMAKE_MACOSX_RPATH 1)
set(CMAKE_BUILD_RPATH "${Qat_DIR}/../..")


qt_standard_project_setup()

qt_add_executable(circuitView circuitView.cpp)


target_include_directories (circuitView PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(circuitView
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qat::QatPlotWidgets
	Circuit
)

include(GNUInstallDirs)

install(TARGETS circuitView
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET circuitView
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
