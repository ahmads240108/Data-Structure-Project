cmake_minimum_required(VERSION 3.16)
project(ExprCalculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(ExprCalculator
    main.cpp
    MainWindow.h
    MainWindow.cpp
    Calculator.h
    Calculator.cpp
    ExprTree.h
    ExprTree.cpp
    HistoryFile.h
    HistoryFile.cpp
    LLStack.h
    resources.qrc
)

target_link_libraries(ExprCalculator PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# history.bin is saved in the project folder
target_compile_definitions(ExprCalculator PRIVATE HISTORY_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
