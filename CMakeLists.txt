cmake_minimum_required(VERSION 3.16)

project(workout_planner VERSION 1.0 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts)

qt_add_executable(workout_planner
    main.cpp
    storage.h storage.cpp
    mainwindow.h mainwindow.cpp mainwindow.ui
    hub.h hub.cpp hub.ui
    body.h body.cpp body.ui
    workout.h workout.cpp workout.ui
    dialog.h dialog.cpp dialog.ui
    history.h history.cpp history.ui
)

target_link_libraries(workout_planner PRIVATE Qt6::Widgets Qt6::Charts)

set_target_properties(workout_planner PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)
