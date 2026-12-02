
find_package(Qt6 REQUIRED COMPONENTS Test Widgets)

add_executable(thermora-main-window-test
        MainWindowTest.cpp
        MainWindowTest.h

        ../../resources/thermora.qrc

        ../../src/presentation/shell/MainWindow.cpp
        ../../src/presentation/shell/MainWindow.h

        ../../src/presentation/theme/ThemeManager.cpp
        ../../src/presentation/theme/ThemeManager.h

        ../../src/presentation/widgets/sidebar/Sidebar.cpp
        ../../src/presentation/widgets/sidebar/Sidebar.h

        ../../src/presentation/widgets/cards/ActionCard.cpp
        ../../src/presentation/widgets/cards/ActionCard.h

        ../../src/presentation/widgets/headers/PageHeader.cpp
        ../../src/presentation/widgets/headers/PageHeader.h

        ../../src/presentation/widgets/menu/AppMenuBar.cpp
        ../../src/presentation/widgets/menu/AppMenuBar.h

        ../../src/presentation/screens/welcome/WelcomeScreen.cpp
        ../../src/presentation/screens/welcome/WelcomeScreen.h

        ../../src/presentation/screens/projects/ProjectsPage.cpp
        ../../src/presentation/screens/projects/ProjectsPage.h

        ../../src/presentation/widgets/cards/ProjectCard.cpp
        ../../src/presentation/widgets/cards/ProjectCard.h
)

target_link_libraries(thermora-main-window-test
        PRIVATE
        Qt6::Test
        Qt6::Widgets
)

add_test(
        NAME MainWindowTest
        COMMAND thermora-main-window-test
)

set_tests_properties(MainWindowTest PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

add_executable(thermora-welcome-screen-test
        WelcomeScreenTest.cpp
        WelcomeScreenTest.h

        ../../src/presentation/screens/welcome/WelcomeScreen.cpp
        ../../src/presentation/screens/welcome/WelcomeScreen.h

        ../../src/presentation/widgets/cards/ActionCard.cpp
        ../../src/presentation/widgets/cards/ActionCard.h

        ../../src/presentation/widgets/headers/PageHeader.cpp
        ../../src/presentation/widgets/headers/PageHeader.h
)

target_link_libraries(thermora-welcome-screen-test
        PRIVATE
        Qt6::Test
        Qt6::Widgets
)

add_test(
        NAME WelcomeScreenTest
        COMMAND thermora-welcome-screen-test
)

set_tests_properties(WelcomeScreenTest PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

# Projects Page GUI Tests

add_executable(thermora-projects-page-test
        ProjectsPageTest.cpp
        ProjectsPageTest.h

        ../../src/presentation/screens/projects/ProjectsPage.cpp
        ../../src/presentation/screens/projects/ProjectsPage.h

        ../../src/presentation/widgets/cards/ProjectCard.cpp
        ../../src/presentation/widgets/cards/ProjectCard.h

        ../../src/presentation/widgets/headers/PageHeader.cpp
        ../../src/presentation/widgets/headers/PageHeader.h
)

target_link_libraries(thermora-projects-page-test
        PRIVATE
        Qt6::Test
        Qt6::Widgets
)

add_test(
        NAME ProjectsPageTest
        COMMAND thermora-projects-page-test
)

set_tests_properties(ProjectsPageTest PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)
