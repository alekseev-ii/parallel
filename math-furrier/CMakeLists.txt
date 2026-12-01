cmake_minimum_required(VERSION 4.2)
project(math-furrier)

set(CMAKE_CXX_STANDARD 17)

add_executable(math-furrier
        main.cpp
        furrier.cpp
        furrier.h
        Approximated.cpp
        Approximated.h
        global.h
        global.cpp
        mathplotlib/matplotlibcpp.h
        Plotter.h)

find_package(Python3 REQUIRED COMPONENTS Development)
target_link_libraries(math-furrier Python3::Python)
target_include_directories(math-furrier PRIVATE ${Python3_INCLUDE_DIRS})