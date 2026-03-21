cmake_minimum_required(VERSION 3.16)

project(Machine_control VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)
# find_package(Qt6 REQUIRED COMPONENTS Designer)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(appMachine_control
    main.cpp
)

qt_add_qml_module(appMachine_control
    URI Machine_control
    QML_FILES
        Main.qml
        RESOURCES images.qrc
        QML_FILES
        SOURCES weather.h weather.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appMachine_control PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appMachine_control
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

find_package(Qt6 REQUIRED COMPONENTS Network)
target_link_libraries(appMachine_control PRIVATE Qt6::Network)

target_link_libraries(appMachine_control
    PRIVATE Qt6::Quick
)

install(TARGETS appMachine_control
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
