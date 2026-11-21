#include "WorldGridRender.h"
#include "SFMLUtility.h"

WorldGridRender::WorldGridRender() : WorldGridData() {
}

WorldGridRender::WorldGridRender(NavigationManager* _navigationManager, ResourceManager<sf::Texture>* _textureManager) : m_NavigationManager(_navigationManager), WorldGridData() {
	directionTexture = _textureManager->getResource("Directional_Arrows");
	if (!directionTexture.IsValid()) throw std::runtime_error("Error: Direction texture is not valid!");
}

void WorldGridRender::initGrid() {

	WorldGridData::initGrid();
	if (!gridInitalised) return;
	sf::Vector2f cellSize = utils::toSFML(*getCellSize());

	runFunction([this, cellSize](RenderableData& _renderData, const glm::uvec2& _gridPos) {

		sf::Vector2f worldPosition = utils::toSFML(getWorldLocationFromGrid(_gridPos));

		sf::RectangleShape& rectangle = _renderData.rect;
			rectangle.setFillColor(FREESQUARECOLOUR);
			rectangle.setOutlineColor(SQUAREOUTLINECOLOUR);
			rectangle.setOutlineThickness(-1.f);
			rectangle.setPosition(worldPosition);
			rectangle.setSize(cellSize);

			sf::Sprite& directionSprite = _renderData.directionSprite;
			directionSprite.setTexture(*directionTexture.Get());
			directionSprite.setPosition(worldPosition);
			directionSprite.setTextureRect(sf::IntRect({ 0, 0 }, { 32, 32 }));
			const sf::IntRect rect = directionSprite.getTextureRect();
			directionSprite.setScale({
				cellSize.x / static_cast<float>(rect.size.x),
				cellSize.y / static_cast<float>(rect.size.y) });

		});
}

void WorldGridRender::DebugPathField(WorldGridData<glm::vec2>& _flowField) {
	runFunction([&, this](RenderableData& _renderData, const glm::uvec2& _gridPos) {
		if (glm::vec2* dirCell = _flowField.getCell(_gridPos)) {
			Directions dir = m_NavigationManager->getDirectionFromVec(*dirCell);
			if (dir != Directions::END) {
				_renderData.ShowDirection = true;
				int selectedDir = static_cast<int>(dir);
				_renderData.directionSprite.setTextureRect(sf::IntRect({ (dir % 4) * 32, (dir / 4) * 32}, {32, 32}));
				return;
			}
		}
		_renderData.ShowDirection = false;
	});
}
void WorldGridRender::ResetPathField() {
	runFunction([](RenderableData& _renderData, const glm::uvec2& _gridPos) {
		_renderData.ShowDirection = false;
		});
}

void WorldGridRender::updateGridBlocked() {
	if (!m_NavigationManager) return;
	runFunction([this](RenderableData& _renderData, const glm::uvec2& _gridPos) {
		const uint8_t* cell = m_NavigationManager->getCell(_gridPos);
		if (!cell) return;
		_renderData.rect.setFillColor(*cell ? BLOCKEDSQUARECOLOUR : FREESQUARECOLOUR);

		std::cout << "Grid Pos: (" << _gridPos.x << "," << _gridPos.y << ") "
			<< (*cell ? "Blocked" : "Not Blocked") << '\n';
		});
	ResetPathField();
}

void WorldGridRender::setGridLocationBlocked(const glm::uvec2& _gridPos) {
	if (!m_NavigationManager) return;
	if (RenderableData* renderData = getCell(_gridPos)) {
		uint8_t* blockedCell = m_NavigationManager->getCell(_gridPos);
		*blockedCell = true;
		renderData->rect.setFillColor(BLOCKEDSQUARECOLOUR);
	}
}
void WorldGridRender::setGridWorldLocationBlocked(const glm::vec2& _worldPos) {
	if (!m_NavigationManager) return;
	if (RenderableData* renderData = getCellAtWorld(_worldPos)) {
		uint8_t* blockedCell = m_NavigationManager->getCellAtWorld(_worldPos);
		*blockedCell = true;
		renderData->rect.setFillColor(BLOCKEDSQUARECOLOUR);
	}
}

void WorldGridRender::toggleGridLocationBlocked(const glm::uvec2& _gridPos) {
	if (!m_NavigationManager) return;
	if (RenderableData* renderData = getCell(_gridPos)) {
		uint8_t* blockedCell = m_NavigationManager->getCell(_gridPos);
		*blockedCell = (*blockedCell == true) ? false : true;
		renderData->rect.setFillColor((*blockedCell == true) ? BLOCKEDSQUARECOLOUR : FREESQUARECOLOUR);
	}
}
void WorldGridRender::toggleWorldLocationBlocked(const glm::vec2& _worldPos) {
	if (!m_NavigationManager) return;
	if (RenderableData* renderData = getCellAtWorld(_worldPos)) {
		uint8_t* blockedCell = m_NavigationManager->getCellAtWorld(_worldPos);
		*blockedCell = (*blockedCell == true) ? false : true;
		renderData->rect.setFillColor((*blockedCell == true) ? BLOCKEDSQUARECOLOUR : FREESQUARECOLOUR);
	}
}

void WorldGridRender::render(sf::RenderWindow& _window, const sf::Transform& _viewMatrix) {
	sf::RenderStates renderState(_viewMatrix);

	runFunction([&, this](RenderableData& _renderData, const glm::uvec2& _gridPos) {
		_window.draw(_renderData.rect, renderState);
		if (_renderData.ShowDirection) _window.draw(_renderData.directionSprite, renderState);
		});
}
