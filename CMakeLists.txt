cmake_minimum_required(VERSION 3.20)
project(DockappSwallower)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick Qml)
find_package(X11 REQUIRED)

add_library(dockappswallowerplugin SHARED
    src/plugin.cpp
    src/WindowSwallower.h
    src/WindowSwallower.cpp
)

target_include_directories(dockappswallowerplugin PRIVATE ${X11_INCLUDE_DIR})
target_link_libraries(dockappswallowerplugin PRIVATE Qt6::Core Qt6::Gui Qt6::Quick Qt6::Qml ${X11_LIBRARIES})

# Install the plugin to Qt's QML directory
install(TARGETS dockappswallowerplugin DESTINATION lib/qt6/qml/org/retro/dockappswallower)
install(FILES src/qmldir DESTINATION lib/qt6/qml/org/retro/dockappswallower)
