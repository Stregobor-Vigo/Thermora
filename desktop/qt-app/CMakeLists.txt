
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

add_executable(Thermora
        main.cpp

        resources/thermora.qrc

        src/bootstrap/ApplicationBootstrap.cpp
        src/bootstrap/ApplicationBootstrap.h

        src/presentation/shell/MainWindow.cpp
        src/presentation/shell/MainWindow.h

        src/presentation/screens/welcome/WelcomeScreen.cpp
        src/presentation/screens/welcome/WelcomeScreen.h

        src/presentation/widgets/sidebar/Sidebar.cpp
        src/presentation/widgets/sidebar/Sidebar.h

        src/presentation/widgets/cards/ActionCard.cpp
        src/presentation/widgets/cards/ActionCard.h

        src/presentation/widgets/headers/PageHeader.cpp
        src/presentation/widgets/headers/PageHeader.h

        src/presentation/widgets/menu/AppMenuBar.cpp
        src/presentation/widgets/menu/AppMenuBar.h

        src/presentation/theme/ThemeManager.cpp
        src/presentation/theme/ThemeManager.h

        src/presentation/widgets/cards/ProjectCard.cpp
        src/presentation/widgets/cards/ProjectCard.h
        src/presentation/screens/projects/ProjectsPage.cpp
        src/presentation/screens/projects/ProjectsPage.h
)

target_include_directories(Thermora
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(Thermora
        PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
)

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
