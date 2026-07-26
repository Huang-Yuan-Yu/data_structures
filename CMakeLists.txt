cmake_minimum_required(VERSION 3.28)
project(data_structures)

set(CMAKE_CXX_STANDARD 26)

add_executable(data_structures main.cpp
        five/5_2/Chapter_5_2_2.cpp
        five/5_2/Chapter_5_2.h
        five/5_2/Chapter_5_2_3.cpp
        five/5_2/Service5_2.cpp
        five/5_4/Service5_4.cpp
        five/5_5/Service5_5.cpp
        six/Part6.cpp
        seven/Part7_1.cpp
        seven/Part7_3.cpp
        seven/Part7_4.cpp
        eight/Part8.cpp
        util/ArrayUtils.cpp
        util/ArrayUtils.h
        exam/ExamPaper2025.cpp
        exam/ExamPaper2025.h
        exam/examPaper2024.cpp
        exam/examPaper2024.h
)
