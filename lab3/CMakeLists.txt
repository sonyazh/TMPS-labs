cmake_minimum_required(VERSION 3.16)
project(smart_home_lab3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SMART_HOME_SOURCES
    src/Command.cpp
    src/ConsoleObserver.cpp
    src/HomeComponent.cpp
    src/HomeObserver.cpp
    src/HomeState.cpp
    src/SmartHome.cpp
)

add_library(smart_home_core ${SMART_HOME_SOURCES})
target_include_directories(smart_home_core PUBLIC include)

add_executable(smart_home src/ConsoleUI.cpp src/main.cpp)
target_link_libraries(smart_home PRIVATE smart_home_core)

enable_testing()
add_executable(smart_home_tests tests/test_main.cpp)
target_link_libraries(smart_home_tests PRIVATE smart_home_core)
add_test(NAME smart_home_tests COMMAND smart_home_tests)
