cmake_minimum_required(VERSION 4.2)
project(math-furrier)

set(CMAKE_CXX_STANDARD 14)

add_executable(math-furrier
        main.cpp
        furrier.cpp
        furrier.h
        Approximated.cpp
        Approximated.h
        global.h
        global.h
        global.cpp)