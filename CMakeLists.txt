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

file(GLOB_RECURSE SOURCES_AND_HEADERS
	"./src/Game/*.cpp"
	"./src/entities/*.cpp"
	"./src/entityManager/*.cpp"
	"src/components/*.hpp"
    "src/entities/*.hpp"
    "src/entityManager/*.hpp"
    "src/Game/*.hpp"
)

add_executable(${PROJECT_NAME} src/main.cpp ${SOURCES_AND_HEADERS})

target_include_directories(${PROJECT_NAME} PUBLIC 
	"./src/components"
	"./src/entityManager"
	"./src/entities"
	"./src/Game"
)

target_link_libraries(${PROJECT_NAME} PUBLIC SFML::Graphics)
