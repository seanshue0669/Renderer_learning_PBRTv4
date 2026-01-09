cmake_minimum_required(VERSION 3.16)
project(MyRenderer CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/util)

add_executable(MyRenderer
    main.cpp
    util/threadpool.cpp
    util/film.cpp
)
