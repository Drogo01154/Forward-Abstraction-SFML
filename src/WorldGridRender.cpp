#include "WorldGridRender.h"
#include "Utility.h"

WorldGridRender::WorldGridRender() {
	gridShapes = std::make_unique<WorldGridData<sf::RectangleShape>>();
	initGrid();
}
WorldGridRender::WorldGridRender(float _startX, float _startY, int _gridWidth, int _gridLength, float _worldWidth, float _worldLength) {
	gridShapes = std::make_unique<WorldGridData<sf::RectangleShape>>(_startX, _startY, _gridWidth, _gridLength, _worldWidth, _worldLength);
	initGrid();
}

void WorldGridRender::initGrid() {
	if (isGridInitialised()) return;

	sf::Vector2f cellSize = utils::toSFML(*getCellSize());

	runFunction([this, cellSize](sf::RectangleShape* _rectangle, const glm::uvec2& _gridPos) {
		_rectangle->setFillColor(sf::Color(0, 0, 0)); 
		_rectangle->setOutlineColor(sf::Color(1, 0, 0));
		_rectangle->setPosition(utils::toSFML(getWorldLocationFromGrid(_gridPos)));
		_rectangle->setSize(cellSize);
		});
}

void WorldGridRender::render(sf::RenderWindow& _window) {
	runFunction([&, this](sf::RectangleShape* _rectangle, const glm::uvec2& _gridPos) {
		_window.draw(*_rectangle);
		});
}
