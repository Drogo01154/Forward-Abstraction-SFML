#pragma once
#include "WorldGridData.h"
#include <SFML/Graphics.hpp>
#include <memory>

class WorldGridRender : public WorldGridData<sf::RectangleShape> {
public:

	void render(sf::RenderWindow& window);

protected:

	virtual void createGrid(const glm::uvec2& _gridSize) override;

	void initGrid();
};