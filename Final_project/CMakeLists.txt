cmake_minimum_required(VERSION 3.10)
project(FinalProject)

set(CMAKE_CXX_STANDARD 17)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# BinarySerialization 
add_executable(BinarySerialization
    BinarySerialization.cpp
)

# xml 
add_executable(xml
    xml.cpp
    tinyxml2.cpp
)
