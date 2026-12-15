
cmake_minimum_required(VERSION 3.25)

project(MySecondGame LANGUAGES CXX)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include the game subdirectory
add_subdirectory(MySecondGame)
