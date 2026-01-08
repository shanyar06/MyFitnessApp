cmake_minimum_required(VERSION 3.20)
project(MyFitnessApp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/AppState.cpp
    src/screens/HomeScreen.cpp
    src/screens/RunStartScreen.cpp
    src/screens/StrengthLogScreen.cpp
    src/screens/RunTrackingScreen.cpp
    src/screens/RunSummaryScreen.cpp
    src/widgets/LineChart.cpp
)

set(HEADERS
    src/MainWindow.h
    src/AppState.h
    src/screens/HomeScreen.h
    src/screens/RunStartScreen.h
    src/screens/StrengthLogScreen.h
    src/screens/RunTrackingScreen.h
    src/screens/RunSummaryScreen.h
    src/widgets/LineChart.h
)

qt_add_executable(MyFitnessApp
    ${SOURCES}
    ${HEADERS}
)

target_link_libraries(MyFitnessApp PRIVATE Qt6::Widgets)
