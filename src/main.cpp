
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>

#include <imgui-SFML.h>
#include <imgui.h>
#include <input.h>

void windowProcess(sf::RenderWindow* window, Input* input) {
    while (const std::optional event = window->pollEvent()) {
        ImGui::SFML::ProcessEvent(*window, *event);
        if (event->is<sf::Event::Closed>()) {
            window->close();
        }
        else if (const auto* e = event->getIf<sf::Event::Resized>()) {
            window->setView(sf::View(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(e->size))));
        }
        else if (const auto* e = event->getIf<sf::Event::KeyPressed>()) {
            input->setKeyDown(static_cast<int>(e->code));
        }
        else if (const auto* e = event->getIf<sf::Event::KeyReleased>()) {
            input->setKeyUp(static_cast<int>(e->code));
        }
        else if (const auto* e = event->getIf<sf::Event::MouseMoved>()) {
            input->setMousePosition(e->position);
        }
        else if (const auto* e = event->getIf<sf::Event::MouseButtonPressed>()) {
            input->setMouseButtonDown(e->button);
        }
        else if (const auto* e = event->getIf<sf::Event::MouseButtonReleased>()) {
            input->setMouseButtonUp(e->button);
        }
    }
}

int main() {

    sf::RenderWindow window(sf::VideoMode({ 1900, 1080 }), "RTS-Forward-Abstraction");
    window.setFramerateLimit(60);

    ImGui::SFML::Init(window);

    sf::Clock deltaClock;

    Input input;

    while (window.isOpen()) {
        windowProcess(&window, &input);

        ImGui::SFML::Update(window, deltaClock.restart());

        ImGui::Begin("Hello, world!");

        ImGui::End();

        // Clear frame.
        window.clear();
        ImGui::SFML::Render(window);
        // Display Frame.
        window.display();

    }

    ImGui::SFML::Shutdown();
        

	//WorldGridRender(glm::vec2(0, 0), glm::uvec2(10, 10), glm::vec2(1000));

    /*
    sf::RenderWindow window(sf::VideoMode(200, 200), "SFML works!");
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear();
        window.draw(shape);
        window.display();
    }

    return 0;
    */
}