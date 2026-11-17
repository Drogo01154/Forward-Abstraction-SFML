cmake_minimum_required(VERSION 3.28)
project(Forward_Abstraction_SFML LANGUAGES CXX)

include(FetchContent)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

add_subdirectory(dependencies)
add_subdirectory(src)

target_include_directories(Forward_Abstraction_SFML PRIVATE include)