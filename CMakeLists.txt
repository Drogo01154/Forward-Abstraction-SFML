cmake_minimum_required(VERSION 3.28)
project(Forward_Abstraction_SFML LANGUAGES CXX)

include(FetchContent)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)


FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        0af55ccecd98d4e5a8d1fad7de25ba429d60e863 # 1.0.1
)
FetchContent_MakeAvailable(glm)
FetchContent_MakeAvailable(SFML)

add_executable(Forward_Abstraction_SFML 
    src/main.cpp
    src/WorldGridRender.cpp
 "include/WorldGridBase.h" "include/Utility.h")

target_include_directories(Forward_Abstraction_SFML PRIVATE include)
target_link_libraries(Forward_Abstraction_SFML PRIVATE glm::glm)
target_link_libraries(Forward_Abstraction_SFML PRIVATE SFML::Graphics)

