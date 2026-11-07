#include "WorldGridRender.h"
#include "Utility.h"


void WorldGridRender::createGrid(const glm::uvec2& _gridSize) {

	if (gridInitalised) return;

	WorldGridData::createGrid(_gridSize);

	sf::Vector2f cellSize = utils::toSFML(*getCellSize());

	runFunction([this, cellSize](sf::RectangleShape& _rectangle, const glm::uvec2& _gridPos) {
		_rectangle.setFillColor(sf::Color(0, 0, 0));
		_rectangle.setOutlineColor(sf::Color(1, 0, 0));
		_rectangle.setPosition(utils::toSFML(getWorldLocationFromGrid(_gridPos)));
		_rectangle.setSize(cellSize);
		});
}

void WorldGridRender::render(sf::RenderWindow& _window) {
	runFunction([&, this](sf::RectangleShape& _rectangle, const glm::uvec2& _gridPos) {
		_window.draw(_rectangle);
		});
}
