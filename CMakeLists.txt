cmake_minimum_required(VERSION 3.10)
project(steam-engine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(steam-engine 
    src/main.cpp 
    src/engine.cpp
)
