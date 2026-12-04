#include "CameraManager.h"
#include "input.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include "Core/ResourceManager.h"
#include <imgui-SFML.h>
#include <imgui.h>
#include <SFML/Graphics.hpp>

using TextureInstance = Instance<std::string, sf::Texture>;

struct WindowConfig {
    std::string title = "Application";
    uint32_t    windowWidth = 1920;
    uint32_t    windowHeight = 1080;
    uint32_t    ImGuiWindowWidth = 400;
    uint32_t    ImGuiWindowHeight = 800;
    bool        vsync = true;
};

struct ApplicationContext {

    ApplicationContext(const WindowConfig& _cfg) : m_textureManager({ ".png", ".jpg", ".jpeg", ".bmp", ".tga", ".gif", ".psd", ".hdr", "pic" ,"pnm" },
        [](const std::string& _filename, const std::wstring& _filePath, const std::string& _extention)->std::shared_ptr<sf::Texture> {
            std::shared_ptr<sf::Texture> texture = std::make_shared<sf::Texture>();
            if (!texture->loadFromFile(_filePath)) {
                std::cout << "Failed to load texture: " << _filename << '\n';
                return nullptr;
            }
            return texture;
        }) 
    {
        m_window = std::make_shared<sf::RenderWindow>(sf::VideoMode({ _cfg.windowWidth, _cfg.windowHeight }), _cfg.title);
        m_ImGuiWindow = std::make_shared<sf::RenderWindow>(sf::VideoMode({ _cfg.ImGuiWindowWidth, _cfg.ImGuiWindowHeight }), (_cfg.title + " ImGui Menu:").c_str());

        m_window->setVerticalSyncEnabled(_cfg.vsync);   // main window only
        m_window->setMouseCursorVisible(false);
        m_ImGuiWindow->setFramerateLimit(60);

        if (!ImGui::SFML::Init(*m_ImGuiWindow))
            throw std::runtime_error("ImGui-SFML init failed");
    }

    std::shared_ptr<sf::RenderWindow> m_window;;
    std::shared_ptr<sf::RenderWindow> m_ImGuiWindow;;
	CameraManager m_cameraManager;
	Input m_input;
	ResourceManager<sf::Texture> m_textureManager;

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

    ApplicationContext m_applicationContext;
private:
    
    bool m_running = true;
};