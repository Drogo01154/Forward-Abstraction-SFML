#pragma once
#include "WorldGridData.h"
#include <SFML/Graphics.hpp>
#include <memory>

class WorldGridRender {
public:
	WorldGridRender();
	WorldGridRender(float _startX, float _startY, int _gridWidth, int _gridLength, float _worldWidth, float _worldLength);
	WorldGridRender(const glm::vec2& _startPos, const glm::ivec2& _gridSize, const glm::vec2& _worldSize);

	void render(sf::RenderWindow& window);

protected:

	void initGrid();

	std::unique_ptr <WorldGridData<sf::RectangleShape>>gridShapes = nullptr;
};