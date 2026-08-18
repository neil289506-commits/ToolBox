cmake_minimum_required(VERSION 3.21)
project(QtToolbox VERSION 2.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets Gui)
qt_add_executable(QtToolbox WIN32
 src/main.cpp src/mainwindow.h src/mainwindow.cpp
 src/model.h src/model.cpp src/settingsdialog.h src/settingsdialog.cpp
 src/appdialog.h src/appdialog.cpp src/groupdialog.h src/groupdialog.cpp
 src/loadingwindow.h src/loadingwindow.cpp src/resource.qrc app.rc)
target_link_libraries(QtToolbox PRIVATE Qt6::Widgets Qt6::Gui)
if(WIN32)
 set_property(TARGET QtToolbox PROPERTY WIN32_EXECUTABLE ON)
 target_compile_definitions(QtToolbox PRIVATE NOMINMAX UNICODE _UNICODE)
 target_link_libraries(QtToolbox PRIVATE shell32 dwmapi)
endif()
