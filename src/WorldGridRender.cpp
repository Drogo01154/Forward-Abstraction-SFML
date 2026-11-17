#include "WorldGridRender.h"
#include "SFMLUtility.h"

WorldGridRender::WorldGridRender() : WorldGridData() {
	initGrid();
}
WorldGridRender::WorldGridRender(float _startX, float _startY, uint32_t _gridWidth, uint32_t _gridLength, float _worldWidth, float _worldLength)
	: WorldGridData(_startX, _startY, _gridWidth, _gridLength, _worldWidth, _worldLength) {
	initGrid();
}
WorldGridRender::WorldGridRender(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize)
	: WorldGridData(_startPos, _gridSize, _worldSize) {
	initGrid();
}

void WorldGridRender::addDirectionTexture(TextureInstance _directionTexture) {
	directionTexture = _directionTexture;
}

void WorldGridRender::initGrid() {
	sf::Vector2f cellSize = utils::toSFML(*getCellSize());

	runFunction([this, cellSize](sf::RectangleShape& _rectangle, const glm::uvec2& _gridPos) {
		_rectangle.setFillColor(sf::Color(40, 40, 40));
		_rectangle.setOutlineColor(sf::Color(200, 200, 200));
		_rectangle.setOutlineThickness(-1.f);
		_rectangle.setPosition(utils::toSFML(getWorldLocationFromGrid(_gridPos)));
		_rectangle.setSize(cellSize);
		});
}

void WorldGridRender::render(sf::RenderWindow& _window, const sf::Transform& _viewMatrix) {
	runFunction([&, this](sf::RectangleShape& _rectangle, const glm::uvec2& _gridPos) {
		_window.draw(_rectangle, sf::RenderStates(_viewMatrix));
		});
}
