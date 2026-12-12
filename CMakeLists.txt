
cmake_minimum_required(VERSION 3.20)

project(raylibgamejamgame_msg)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG master
)

FetchContent_MakeAvailable(raylib)

add_executable(raylibgamejamgame_msg WIN32 main.cpp)

target_link_libraries(raylibgamejamgame_msg PRIVATE raylib)


