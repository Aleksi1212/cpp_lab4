cmake_minimum_required(VERSION 3.14)
project(Lab4)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(UTILS_DIR ${CMAKE_SOURCE_DIR}/utils)

file(GLOB LAB4_SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)
add_executable(Lab4 ${LAB4_SOURCES})

if (EXISTS UTILS_DIR)
    include_directories(UTILS_DIR)

    file(GLOB UTILS_SOURCES ${UTILS_DIR}/*.cpp)
    add_library(utils STATIC ${UTILS_SOURCES})

    target_link_libraries(Lab4 PRIVATE utils)
endif()