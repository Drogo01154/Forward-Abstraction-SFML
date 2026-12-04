#include "SFML_Framework/Application.h"
#include "SFML_Debugger/SFMLUtility.h"
#include <iostream>
#include <SFML/Graphics.hpp>

#include "SFML_Framework/ImGuiHelpers.h"

Application::Application(const WindowConfig& _cfg) : m_applicationContext(_cfg) {

}

Application::~Application() {
    ImGui::SFML::Shutdown();   
}

void Application::run() {
	onInit();

    sf::Clock deltaClock;

    while (m_applicationContext.m_window->isOpen()) {
        onEventProcess();

        sf::Time time = deltaClock.restart();

        float dt = std::min(time.asSeconds(), 0.1f);          // clamp after pauses / window drags

        onUpdate(dt);
        m_applicationContext.m_cameraManager.update(dt);
        m_applicationContext.m_input.update();

        m_applicationContext.m_window->setActive(true);
        m_applicationContext.m_window->clear();

        onRender(utils::toSf(m_applicationContext.m_cameraManager.getViewMatrix()));
        
        m_applicationContext.m_window->display();

        if (m_applicationContext.m_ImGuiWindow->isOpen()) {
            ImGui::SFML::Update(*m_applicationContext.m_ImGuiWindow, time);

            ImGui::SetNextWindowPos(ImVec2(0.f, 0.f));
            ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
            ImGui::Begin("Debug", nullptr,
                ImGuiWindowFlags_NoDecoration |          // no title bar, resize grip, scrollbar from the frame
                ImGuiWindowFlags_NoMove |
                ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoBringToFrontOnFocus);

            onImGuiRender();

            ImGui::End();

            m_applicationContext.m_ImGuiWindow->clear();
            ImGui::SFML::Render(*m_applicationContext.m_ImGuiWindow);
            m_applicationContext.m_ImGuiWindow->display();
        }
       
    }
}

void Application::onEventProcess() {
    while (const std::optional event = m_applicationContext.m_window->pollEvent()) {
       
        if (event->is<sf::Event::Closed>()) {
            m_applicationContext.m_window->close();
        }
        else if (const auto* e = event->getIf<sf::Event::Resized>()) {
            m_applicationContext.m_window->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(e->size))));
            if (auto cam = m_applicationContext.m_cameraManager.getSelectedCamera()) {
                cam->setViewport(glm::vec2(e->size.x, e->size.y));
            }
        }
        else if (const auto* e = event->getIf<sf::Event::Resized>()) {
            m_applicationContext.m_window->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(e->size))));
        }
        else if (const auto* e = event->getIf<sf::Event::KeyPressed>()) {
            m_applicationContext.m_input.setKeyDown(e->code);
        }
        else if (const auto* e = event->getIf<sf::Event::KeyReleased>()) {
            m_applicationContext.m_input.setKeyUp(e->code);
        }
        else if (const auto* e = event->getIf<sf::Event::MouseMoved>()) {
            m_applicationContext.m_input.setMousePosition(e->position);
        }
        else if (const auto* e = event->getIf<sf::Event::MouseButtonPressed>()) {
            m_applicationContext.m_input.setMouseButtonDown(e->button);
        }
        else if (const auto* e = event->getIf<sf::Event::MouseButtonReleased>()) {
            m_applicationContext.m_input.setMouseButtonUp(e->button);
        }
        else if (const auto* e = event->getIf<sf::Event::MouseWheelScrolled>()) {
            m_applicationContext.m_input.setMouseWheelDelta(e->delta);
        }
    }

    while (const std::optional event = m_applicationContext.m_ImGuiWindow->pollEvent()) {
        ImGui::SFML::ProcessEvent(*m_applicationContext.m_ImGuiWindow, *event);
        if (event->is<sf::Event::Closed>()) {
            m_applicationContext.m_ImGuiWindow->close();
        }
        else if (const auto* r = event->getIf<sf::Event::Resized>()) {
            m_applicationContext.m_ImGuiWindow->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(r->size))));
        }
           
    }
}