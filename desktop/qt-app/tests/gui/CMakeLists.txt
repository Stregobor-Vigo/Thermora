find_package(Qt6 REQUIRED COMPONENTS Test Widgets)

add_executable(thermora-main-window-test
        MainWindowTest.cpp
        MainWindowTest.h

        ../../src/presentation/shell/MainWindow.cpp
        ../../src/presentation/shell/MainWindow.h

        ../../src/presentation/screens/welcome/WelcomeScreen.cpp
        ../../src/presentation/screens/welcome/WelcomeScreen.h
)

target_link_libraries(thermora-main-window-test
        PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Test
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
)

target_link_libraries(thermora-welcome-screen-test
        PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Test
)

add_test(
        NAME WelcomeScreenTest
        COMMAND thermora-welcome-screen-test
)

set_tests_properties(WelcomeScreenTest PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)