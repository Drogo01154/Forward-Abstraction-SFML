#include "CameraManager.h"
#include "input.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include "Core/ResourceManager.h"
#include <imgui-SFML.h>
#include <imgui.h>

using TextureInstance = Instance<std::string, sf::Texture>;

struct WindowConfig {
    std::string title = "Application";
    uint32_t    windowWidth = 1920;
    uint32_t    windowHeight = 1080;
    uint32_t    ImGuiWindowWidth = 400;
    uint32_t    ImGuiWindowHeight = 800;
    bool        vsync = true;
};

class Application {
public:
    Application(const WindowConfig& _config);
    virtual ~Application();

    void run();
protected:
    virtual void onInit() {}
    virtual void onUpdate(float _dt) {}
    virtual void onRender(const  sf::Transform& _viewMatrix) {}
    virtual void onImGuiRender() {}
    virtual void onEventProcess();

    std::shared_ptr<sf::RenderWindow> m_window;
    std::shared_ptr<sf::RenderWindow> m_ImGuiWindow;
    CameraManager m_cameras;
    Input m_input;

    ResourceManager<sf::Texture> m_textureManager;
private:
    
    bool m_running = true;
};