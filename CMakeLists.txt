cmake_minimum_required(VERSION 3.16)
project(SpaceSweeperPro VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(SpaceSweeperPro
    main.cpp
    mainwindow.cpp
    mainwindow.h
    sweeperengine.cpp
    sweeperengine.h
    scanworker.cpp
    scanworker.h
    spacechartwidget.cpp
    spacechartwidget.h
    statsdialog.h
    logdialog.h
)

target_link_libraries(SpaceSweeperPro PRIVATE Qt6::Widgets)
