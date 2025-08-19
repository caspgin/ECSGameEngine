cmake_minimum_required(VERSION 3.31.0)

project(ECSEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(SFML_DIR "$ENV{SFML_DIR}")

find_package(SFML 3.0.0 REQUIRED COMPONENTS Graphics Window System)

if(NOT SFML_FOUND)
	message(FATAL_ERROR "SFML not found")
endif()

add_executable(${PROJECT_NAME} src/main.cpp)

target_link_libraries(${PROJECT_NAME} PUBLIC SFML::Graphics)
