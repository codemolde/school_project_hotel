cmake_minimum_required(VERSION 3.16)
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

add_executable(school_project_hotel WIN32 MACOSX_BUNDLE
        main.cpp
        MainWindow.cpp
        MainWindow.h
        room.h
        manager.cpp
        manager.h
        BookingDialog.cpp
        BookingDialog.h)

# macOS Bundle configuration
set_target_properties(school_project_hotel PROPERTIES
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_GUI_IDENTIFIER "com.daksh.hotelmanager"
    MACOSX_BUNDLE_BUNDLE_NAME "Hotel Manager"
    MACOSX_BUNDLE_BUNDLE_VERSION "1.0"
    MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
)

target_link_libraries(school_project_hotel
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

