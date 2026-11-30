
cmake_minimum_required(VERSION 3.21)

project(ThermoraDesktop
        VERSION 0.1.0
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS
        Core
        Gui
        Widgets
)

add_executable(thermora-desktop
        main.cpp

        src/bootstrap/ApplicationBootstrap.cpp
        src/bootstrap/ApplicationBootstrap.h

        src/presentation/shell/MainWindow.cpp
        src/presentation/shell/MainWindow.h

        src/presentation/screens/welcome/WelcomeScreen.cpp
        src/presentation/screens/welcome/WelcomeScreen.h
)

target_include_directories(thermora-desktop
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(thermora-desktop
        PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
)

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
