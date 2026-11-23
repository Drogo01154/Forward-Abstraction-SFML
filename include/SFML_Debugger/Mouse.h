#pragma once

#include <SFML/Graphics.hpp>
#include "Core/resourceManager.h"
#include "SFML_Framework/Input.h"

using TextureInstance = Instance<std::string, sf::Texture>;

class Mouse {
public:
	Mouse(ResourceManager<sf::Texture>* _textureManager, Input* _input, sf::RenderWindow* _window) : input(_input), window(_window), shape({64, 64}) {
		renderTexture = _textureManager->getResource("Mouse_Ptr");
		if (!renderTexture.IsValid()) throw std::runtime_error("Error: Mouse texture is not valid!");
		shape.setTexture(renderTexture.Get());
	}

	void updatePosition() { 
		sf::Vector2i pixel = sf::Mouse::getPosition(*window);   // relative to the window
		sf::Vector2f world = window->mapPixelToCoords(pixel);   // also correct if you use a view/zoom
		shape.setPosition(world);
	}

	void render(sf::RenderWindow& window) {
		window.draw(shape);
	}

protected:
	TextureInstance renderTexture;
	sf::RectangleShape shape;
	Input* input;
	sf::RenderWindow* window;
};


