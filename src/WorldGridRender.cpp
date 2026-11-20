#include "WorldGridRender.h"
#include "SFMLUtility.h"

WorldGridRender::WorldGridRender() : WorldGridData() {
}

WorldGridRender::WorldGridRender(NavigationManager* _navigationManager) : m_NavigationManager(_navigationManager), WorldGridData() {

}

WorldGridRender::WorldGridRender(float _startX, float _startY, uint32_t _gridWidth, uint32_t _gridLength, float _worldWidth, float _worldLength)
	: WorldGridData(_startX, _startY, _gridWidth, _gridLength, _worldWidth, _worldLength) {
}
WorldGridRender::WorldGridRender(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize)
	: WorldGridData(_startPos, _gridSize, _worldSize) {
}

void WorldGridRender::addDirectionTexture(TextureInstance _directionTexture) {
	directionTexture = _directionTexture;
}

void WorldGridRender::initGrid() {

	WorldGridData::initGrid();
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

void WorldGridRender::updateGridBlocked() {
	if (!m_NavigationManager) return;
	runFunction([this](sf::RectangleShape& _rectangle, const glm::uvec2& _gridPos) {
		const uint8_t* cell = m_NavigationManager->getCell(_gridPos);
		if (!cell) return;
		_rectangle.setFillColor(*cell ? BLOCKEDSQUARECOLOUR : FREESQUARECOLOUR);

		std::cout << "Grid Pos: (" << _gridPos.x << "," << _gridPos.y << ") "
			<< (*cell ? "Blocked" : "Not Blocked") << '\n';
		});
}

void WorldGridRender::setGridLocationBlocked(const glm::uvec2& _gridPos) {
	if (!m_NavigationManager) return;
	if (sf::RectangleShape* rect = getCell(_gridPos)) {
		uint8_t* blockedCell = m_NavigationManager->getCell(_gridPos);
		*blockedCell = true;
		rect->setFillColor(BLOCKEDSQUARECOLOUR);
	}
}
void WorldGridRender::setGridWorldLocationBlocked(const glm::vec2& _worldPos) {
	if (!m_NavigationManager) return;
	if (sf::RectangleShape* rect = getCellAtWorld(_worldPos)) {
		uint8_t* blockedCell = m_NavigationManager->getCellAtWorld(_worldPos);
		*blockedCell = true;
		rect->setFillColor(BLOCKEDSQUARECOLOUR);
	}
}

void WorldGridRender::toggleGridLocationBlocked(const glm::uvec2& _gridPos) {
	if (!m_NavigationManager) return;
	if (sf::RectangleShape* rect = getCell(_gridPos)) {
		uint8_t* blockedCell = m_NavigationManager->getCell(_gridPos);
		*blockedCell = (*blockedCell == true) ? false : true;
		rect->setFillColor((*blockedCell == true) ? BLOCKEDSQUARECOLOUR : FREESQUARECOLOUR);
	}
}
void WorldGridRender::toggleWorldLocationBlocked(const glm::vec2& _worldPos) {
	if (!m_NavigationManager) return;
	if (sf::RectangleShape* rect = getCellAtWorld(_worldPos)) {
		uint8_t* blockedCell = m_NavigationManager->getCellAtWorld(_worldPos);
		*blockedCell = (*blockedCell == true) ? false : true;
		rect->setFillColor((*blockedCell == true) ? BLOCKEDSQUARECOLOUR : FREESQUARECOLOUR);
	}
}

void WorldGridRender::render(sf::RenderWindow& _window, const sf::Transform& _viewMatrix) {
	runFunction([&, this](sf::RectangleShape& _rectangle, const glm::uvec2& _gridPos) {
		_window.draw(_rectangle, sf::RenderStates(_viewMatrix));
		});
}
