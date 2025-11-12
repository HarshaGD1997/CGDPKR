cmake_minimum_required(VERSION 3.20)

#Project info
project(PokerGame VERSION 1.0 LANGUAGES CXX)

#Set C++ Standards
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Enable warning 
add_compile_options(-Wall -Wextra)

#Find SDL3
find_package(SDL3 REQUIRED)
find_package(SDL3_ttf REQUIRED)
find_package(SDL3_image REQUIRED)

#Include directory for headers
include_directories(include)

#Collect sources automatically
file(GLOB_RECURSE SOURCES "src/*.cpp")

#Create Executable
add_executable(${PROJECT_NAME} ${SOURCES})

#Link SDL3
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3 SDL3_ttf::SDL3_ttf SDL3_image::SDL3_image)
