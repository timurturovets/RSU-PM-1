cmake_minimum_required(VERSION 4.0)
project(sem3_lab1)

set(CMAKE_CXX_STANDARD 20)

add_executable(sem3_lab1 main.c
        src/task1.c
        src/task2.c
        src/task3.c
        include/task3.h
        include/task1.h
        include/task2.h
        include/task4.h
        src/task4.c)
