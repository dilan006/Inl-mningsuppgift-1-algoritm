cmake_minimum_required(VERSION 4.0)
project(untitled)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled main.cpp
        SortStrategy.cpp
        SortStrategy.h
        EventQueue.cpp
        EventQueue.h
        EventLog.cpp
        EventLog.h
        Event.h
        AlarmSet.cpp
        AlarmSet.h)
