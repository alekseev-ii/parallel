cmake_minimum_required(VERSION 4.2)
project(math-furrier)

set(CMAKE_CXX_STANDARD 14)

add_executable(math-furrier
        main.cpp
        furrier.cpp
        furrier.h
        Approxed.cpp
        Approxed.h
        constants.h)