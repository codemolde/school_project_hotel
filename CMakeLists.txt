cmake_minimum_required(VERSION 3.31)
project(school_project_hotel)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

add_executable(school_project_hotel main.cpp
        MainWindow.cpp
        MainWindow.h
        room.h
        manager.cpp
        manager.h
        BookingDialog.cpp
        BookingDialog.h)
target_link_libraries(school_project_hotel
        Qt::Core
        Qt::Gui
        Qt::Widgets
)
