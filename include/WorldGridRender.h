#pragma once
#include "WorldGridData.h"
#include <SFML/Graphics.hpp>
#include <memory>

class WorldGridRender : public WorldGridData<sf::RectangleShape> {
public:

	WorldGridRender();
	WorldGridRender(float _startX, float _startY, uint32_t _gridWidth, uint32_t _gridLength, float _worldWidth, float _worldLength);
	WorldGridRender(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize);

	void render(sf::RenderWindow& window, const sf::Transform& _viewMatrix);

protected:
	virtual void initGrid() override;
};