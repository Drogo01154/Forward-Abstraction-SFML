add_executable(Forward_Abstraction_SFML 
   main.cpp
    WorldGridRender.cpp
    NavigationManager.cpp
    Application.cpp
    ForwardAbstractionDebugger.cpp
    ControlPointManager.cpp
    ControlPointRender.cpp
 "Application.cpp" "ForwardAbstractionDebugger.cpp" "ControlPointManager.cpp")

add_custom_command(TARGET Forward_Abstraction_SFML POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/res
        $<TARGET_FILE_DIR:Forward_Abstraction_SFML>/res
)

target_link_libraries(Forward_Abstraction_SFML PRIVATE glm::glm)
target_link_libraries(Forward_Abstraction_SFML PRIVATE SFML::Graphics)
target_link_libraries(Forward_Abstraction_SFML PRIVATE ImGui-SFML::ImGui-SFML)
target_link_libraries(Forward_Abstraction_SFML PRIVATE nlohmann_json::nlohmann_json)

