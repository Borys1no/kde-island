
cmake_minimum_required(VERSION 3.21)

project(KdeIsland
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Qml DBus)

qt_standard_project_setup()

qt_add_executable(kde-island
    src/main.cpp
    src/core/WindowState.cpp
    src/core/WindowState.h
    src/core/NotificationReceiver.cpp
    src/core/NotificationReceiver.h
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
