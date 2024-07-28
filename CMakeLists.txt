cmake_minimum_required(VERSION 3.28)
project(my_c___project)

set(CMAKE_CXX_STANDARD 26)

add_executable(my_c___project main.cpp
        five/5_2_2/Chapter_5_2_2.cpp
        five/5_2_2/Chapter_5_2.h
        five/5_2_2/Chapter_5_2_3.cpp
)
