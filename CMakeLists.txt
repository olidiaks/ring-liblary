cmake_minimum_required(VERSION 4.1)
project(lab2)

set(CMAKE_CXX_STANDARD 26)
include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG main
)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

add_executable(lab2
        shuffle.cpp
        shuffle.h
        DRG.h)
