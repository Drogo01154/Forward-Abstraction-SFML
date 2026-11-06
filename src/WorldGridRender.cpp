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
WorldGridRender::WorldGridRender(const glm::vec2& _startPos, const glm::ivec2& _gridSize, const glm::vec2& _worldSize) {
	gridShapes = std::make_unique<WorldGridData<sf::RectangleShape>>(_startPos, _gridSize, _worldSize);
	initGrid();
}

void WorldGridRender::initGrid() {
	if (!gridShapes || !gridShapes->isGridInitialised()) return;

	sf::Vector2f cellSize = utils::toSFML(*WorldGridBase::getCellSize());

	gridShapes->runFunction([this, cellSize](sf::RectangleShape* _rectangle, const glm::uvec2& _gridPos) {
		_rectangle->setFillColor(sf::Color(0, 0, 0)); 
		_rectangle->setOutlineColor(sf::Color(1, 0, 0));
		_rectangle->setPosition(utils::toSFML(WorldGridBase::getWorldLocationFromGrid(_gridPos)));
		_rectangle->setSize(cellSize);
		});
}

void WorldGridRender::render(sf::RenderWindow& _window) {
	gridShapes->runFunction([&, this](sf::RectangleShape* _rectangle, const glm::uvec2& _gridPos) {
		_window.draw(*_rectangle);
		});
}
