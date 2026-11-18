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
	if (!gridInitalised) return;
	sf::Vector2f cellSize = utils::toSFML(*getCellSize());

	runFunction([this, cellSize](sf::RectangleShape& _rectangle, const glm::uvec2& _gridPos) {
		_rectangle.setFillColor(FREESQUARECOLOUR);
		_rectangle.setOutlineColor(SQUAREOUTLINECOLOUR);
		_rectangle.setOutlineThickness(-1.f);
		_rectangle.setPosition(utils::toSFML(getWorldLocationFromGrid(_gridPos)));
		_rectangle.setSize(cellSize);
		});
}

void WorldGridRender::updateGridBlocked(WorldGridData<uint8_t>* _blockedGrid) {
	runFunction([_blockedGrid](sf::RectangleShape& _rectangle, const glm::uvec2& _gridPos) {
		_rectangle.setFillColor(*_blockedGrid->getCell(_gridPos) == true ? BLOCKEDSQUARECOLOUR : FREESQUARECOLOUR);
		});
}

void WorldGridRender::setGridLocationBlocked(const glm::uvec2& _gridPos) {
	if (sf::RectangleShape* rect = getCell(_gridPos)) {

	}
}
void WorldGridRender::setGridWorldLocationBlocked(const glm::vec2& _worldPos) {
	if (sf::RectangleShape* rect = getCellAtWorld(_worldPos)) {

	}
}

void WorldGridRender::toggleGridLocationBlocked(WorldGridData<uint8_t>* _blockedGrid, const glm::uvec2& _gridPos) {
	if (sf::RectangleShape* rect = getCell(_gridPos)) {
		uint8_t* blockedCell = _blockedGrid->getCell(_gridPos);
		*blockedCell = (*blockedCell == true) ? false : true;
		rect->setFillColor((*blockedCell == true) ? BLOCKEDSQUARECOLOUR : FREESQUARECOLOUR);
	}
}
void WorldGridRender::toggleWorldLocationBlocked(WorldGridData<uint8_t>* _blockedGrid, const glm::vec2& _worldPos) {
	if (sf::RectangleShape* rect = getCellAtWorld(_worldPos)) {
		uint8_t* blockedCell = _blockedGrid->getCellAtWorld(_worldPos);
		*blockedCell = (*blockedCell == true) ? false : true;
		rect->setFillColor((*blockedCell == true) ? BLOCKEDSQUARECOLOUR : FREESQUARECOLOUR);
	}
}

void WorldGridRender::render(sf::RenderWindow& _window, const sf::Transform& _viewMatrix) {
	runFunction([&, this](sf::RectangleShape& _rectangle, const glm::uvec2& _gridPos) {
		_window.draw(_rectangle, sf::RenderStates(_viewMatrix));
		});
}
