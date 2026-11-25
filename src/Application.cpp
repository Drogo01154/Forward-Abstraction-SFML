#include "SFML_Framework/Application.h"
#include "SFML_Debugger/SFMLUtility.h"
#include <iostream>

#include "SFML_Framework/ImGuiHelpers.h"

Application::Application(const WindowConfig& _cfg) 
    : m_textureManager({".png", ".jpg", ".jpeg", ".bmp", ".tga", ".gif", ".psd", ".hdr", "pic" ,"pnm"},
        [](const std::string& _filename, const std::wstring& _filePath, const std::string& _extention)->std::shared_ptr<sf::Texture> {
            auto texture = std::make_shared<sf::Texture>();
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

Application::~Application() {
    ImGui::SFML::Shutdown();   
}

void Application::run() {
	onInit();

    sf::Clock deltaClock;

    while (m_window->isOpen()) {
        onEventProcess();

        sf::Time time = deltaClock.restart();

        float dt = std::min(time.asSeconds(), 0.1f);          // clamp after pauses / window drags

        onUpdate(dt);
        m_cameras.update(dt);
        m_input.update();

        m_window->setActive(true);
        m_window->clear();

        onRender(utils::toSf(m_cameras.getViewMatrix()));
        
        m_window->display();

        if (m_ImGuiWindow->isOpen()) {
            ImGui::SFML::Update(*m_ImGuiWindow, time);

            ImGui::SetNextWindowPos(ImVec2(0.f, 0.f));
            ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
            ImGui::Begin("Debug", nullptr,
                ImGuiWindowFlags_NoDecoration |          // no title bar, resize grip, scrollbar from the frame
                ImGuiWindowFlags_NoMove |
                ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoBringToFrontOnFocus);

            onImGuiRender();

            ImGui::End();

            m_ImGuiWindow->clear();
            ImGui::SFML::Render(*m_ImGuiWindow);
            m_ImGuiWindow->display();
        }
       
    }
}

void Application::onEventProcess() {
    while (const std::optional event = m_window->pollEvent()) {
       
        if (event->is<sf::Event::Closed>()) {
            m_window->close();
        }
        else if (const auto* e = event->getIf<sf::Event::Resized>()) {
            m_window->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(e->size))));
            if (auto cam = m_cameras.getSelectedCamera()) {
                cam->setViewport(glm::vec2(e->size.x, e->size.y));
            }
        }
        else if (const auto* e = event->getIf<sf::Event::Resized>()) {
            m_window->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(e->size))));
        }
        else if (const auto* e = event->getIf<sf::Event::KeyPressed>()) {
            m_input.setKeyDown(e->code);
        }
        else if (const auto* e = event->getIf<sf::Event::KeyReleased>()) {
            m_input.setKeyUp(e->code);
        }
        else if (const auto* e = event->getIf<sf::Event::MouseMoved>()) {
            m_input.setMousePosition(e->position);
        }
        else if (const auto* e = event->getIf<sf::Event::MouseButtonPressed>()) {
            m_input.setMouseButtonDown(e->button);
        }
        else if (const auto* e = event->getIf<sf::Event::MouseButtonReleased>()) {
            m_input.setMouseButtonUp(e->button);
        }
        else if (const auto* e = event->getIf<sf::Event::MouseWheelScrolled>()) {
            m_input.setMouseWheelDelta(e->delta);
        }
    }

    while (const std::optional event = m_ImGuiWindow->pollEvent()) {
        ImGui::SFML::ProcessEvent(*m_ImGuiWindow, *event);
        if (event->is<sf::Event::Closed>()) {
            m_ImGuiWindow->close();
        }
        else if (const auto* r = event->getIf<sf::Event::Resized>()) {
            m_ImGuiWindow->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(r->size))));
        }
           
    }
}