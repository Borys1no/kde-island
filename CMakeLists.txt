
cmake_minimum_required(VERSION 3.21)

project(KdeIsland
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Qml DBus Test)

qt_standard_project_setup()

qt_add_executable(kde-island
    src/main.cpp
    src/core/WindowState.cpp
    src/core/WindowState.h
    src/core/NotificationReceiver.cpp
    src/core/NotificationReceiver.h
    src/core/MediaPlayer.cpp
    src/core/MediaPlayer.h
)

qt_add_qml_module(kde-island
    URI KdeIsland
    VERSION 1.0
    QML_FILES
    qml/Main.qml
    qml/components/Island.qml
    qml/components/MediaPlayer.qml
)

target_link_libraries(kde-island
    PRIVATE
    Qt6::Quick
    Qt6::Qml
    Qt6::DBus
)

enable_testing()

qt_add_executable(tst_windowstate
    tests/tst_windowstate.cpp
    src/core/WindowState.cpp
    src/core/WindowState.h
)

target_link_libraries(tst_windowstate
    PRIVATE
    Qt6::Test
    Qt6::DBus
)

add_test(NAME tst_windowstate COMMAND tst_windowstate)

qt_add_executable(tst_mediaplayer
    tests/tst_mediaplayer.cpp
    src/core/MediaPlayer.cpp
    src/core/MediaPlayer.h
)

target_link_libraries(tst_mediaplayer
    PRIVATE
    Qt6::Test
    Qt6::DBus
)

find_program(DBUS_RUN_SESSION_EXECUTABLE dbus-run-session)
if(DBUS_RUN_SESSION_EXECUTABLE)
    add_test(NAME tst_mediaplayer
        COMMAND ${DBUS_RUN_SESSION_EXECUTABLE} -- $<TARGET_FILE:tst_mediaplayer>)
else()
    add_test(NAME tst_mediaplayer COMMAND tst_mediaplayer)
endif()
