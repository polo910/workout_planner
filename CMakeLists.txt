cmake_minimum_required(VERSION 3.16)

project(workout_planner VERSION 1.0 LANGUAGES CXX)

option(BUILD_TESTS "Build tests" OFF)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts)

# wszystko oprócz main.cpp, żeby testy mogły użyć tych samych plików
add_library(planner STATIC
    storage.h storage.cpp
    mainwindow.h mainwindow.cpp mainwindow.ui
    hub.h hub.cpp hub.ui
    body.h body.cpp body.ui
    workout.h workout.cpp workout.ui
    dialog.h dialog.cpp dialog.ui
    history.h history.cpp history.ui
)
target_include_directories(planner PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(planner PUBLIC Qt6::Widgets Qt6::Charts)

qt_add_executable(workout_planner main.cpp)
target_link_libraries(workout_planner PRIVATE planner)

set_target_properties(workout_planner PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

if(BUILD_TESTS)
    enable_testing()
    find_package(Qt6 REQUIRED COMPONENTS Test)
    add_executable(test_app tests/test_app.cpp)
    target_link_libraries(test_app PRIVATE planner Qt6::Test)
    add_test(NAME test_app COMMAND test_app)
    set_tests_properties(test_app PROPERTIES TIMEOUT 60)
endif()
