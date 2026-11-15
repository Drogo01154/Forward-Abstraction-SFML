add_executable(Forward_Abstraction_SFML 
   main.cpp
    WorldGridRender.cpp
    NavigationManager.cpp
    Application.cpp
    ForwardAbstractionDebugger.cpp
 "Application.cpp" "ForwardAbstractionDebugger.cpp")

target_link_libraries(Forward_Abstraction_SFML PRIVATE glm::glm)
target_link_libraries(Forward_Abstraction_SFML PRIVATE SFML::Graphics)
target_link_libraries(Forward_Abstraction_SFML PRIVATE ImGui-SFML::ImGui-SFML)
target_link_libraries(Forward_Abstraction_SFML PRIVATE nlohmann_json::nlohmann_json)

