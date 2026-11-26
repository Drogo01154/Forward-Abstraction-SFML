#include "SFML_Debugger/WorldGridRender.h"
#include "SFML_Debugger/SFMLUtility.h"

WorldGridRender::WorldGridRender() : WorldGridData() {
}

WorldGridRender::WorldGridRender(NavigationManager* _navigationManager, ResourceManager<sf::Texture>* _textureManager) : m_NavigationManager(_navigationManager), WorldGridData() {
	directionTexture = _textureManager->getResource("Directional_Arrows");
	if (!directionTexture.IsValid()) throw std::runtime_error("Error: Direction texture is not valid!");
}

RenderableData WorldGridRender::buildType(uint32_t _x, uint32_t _y) {
	sf::Vector2f cellSize = utils::toSFML(*getCellSize());

	sf::Vector2f worldPosition = utils::toSFML(getWorldLocationFromGrid(glm::uvec2(_x, _y)));

	RenderableData renderData(*directionTexture.Get());

	sf::RectangleShape& rectangle = renderData.rect;
	rectangle.setFillColor(FREESQUARECOLOUR);
	rectangle.setOutlineColor(SQUAREOUTLINECOLOUR);
	rectangle.setOutlineThickness(-1.f);
	rectangle.setPosition(worldPosition);
	rectangle.setSize(cellSize);

	sf::Sprite& directionSprite = renderData.directionSprite;
	directionSprite.setPosition(worldPosition);
	directionSprite.setTextureRect(sf::IntRect({ 0, 0 }, { DIRECTIONTILESIZE, DIRECTIONTILESIZE }));
	const sf::IntRect rect = directionSprite.getTextureRect();
	directionSprite.setScale({
		cellSize.x / static_cast<float>(rect.size.x),
		cellSize.y / static_cast<float>(rect.size.y) });

	return renderData;
}

void WorldGridRender::applyBlocked(RenderableData& _renderData, uint8_t& _cell, bool _blocked) {
	_cell = _blocked ? 1 : 0;
	_renderData.rect.setFillColor(_blocked ? BLOCKEDSQUARECOLOUR : FREESQUARECOLOUR);
}

void WorldGridRender::DebugPathField(WorldGridData<Directions>& _flowField) {
	runFunction([&, this](RenderableData& _renderData, const glm::uvec2& _gridPos) {
		if (Directions* dir = _flowField.getCell(_gridPos)) {
			if (*dir != Directions::END) {
				_renderData.ShowDirection = true;
				int selectedDir = static_cast<int>(*dir);
				_renderData.directionSprite.setTextureRect(
					sf::IntRect({
						(selectedDir % DIRECTIONATLASCOLUMNS) * DIRECTIONTILESIZE,
						(selectedDir / DIRECTIONATLASCOLUMNS) * DIRECTIONTILESIZE },
						{ DIRECTIONTILESIZE, DIRECTIONTILESIZE }));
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
		});
	ResetPathField();
}

void WorldGridRender::setGridLocationBlocked(const glm::uvec2& _gridPos) {
	if (!m_NavigationManager) return;
	RenderableData* renderData = getCell(_gridPos);
	uint8_t* blockedCell = m_NavigationManager->getCell(_gridPos);
	if (!renderData || !blockedCell) return;
	applyBlocked(*renderData, *blockedCell, true);
	
}
void WorldGridRender::setGridWorldLocationBlocked(const glm::vec2& _worldPos) {
	if (!m_NavigationManager) return;
	RenderableData* renderData = getCellAtWorld(_worldPos);
	uint8_t* blockedCell = m_NavigationManager->getCellAtWorld(_worldPos);
	if (!renderData || !blockedCell) return;
	applyBlocked(*renderData, *blockedCell, true);
}

void WorldGridRender::toggleGridLocationBlocked(const glm::uvec2& _gridPos) {
	if (!m_NavigationManager) return;
	RenderableData* renderData = getCell(_gridPos);
	uint8_t* blockedCell = m_NavigationManager->getCell(_gridPos);
	if (!renderData || !blockedCell) return;
	applyBlocked(*renderData, *blockedCell, (*blockedCell == true) ? false : true);
}
void WorldGridRender::toggleWorldLocationBlocked(const glm::vec2& _worldPos) {
	if (!m_NavigationManager) return;
	RenderableData* renderData = getCellAtWorld(_worldPos);
	uint8_t* blockedCell = m_NavigationManager->getCellAtWorld(_worldPos);
	if (!renderData || !blockedCell) return;
	applyBlocked(*renderData, *blockedCell, (*blockedCell == true) ? false : true);
}

void WorldGridRender::render(sf::RenderWindow& _window, const sf::Transform& _viewMatrix) {
	sf::RenderStates renderState(_viewMatrix);

	runFunction([&, this](RenderableData& _renderData, const glm::uvec2& _gridPos) {
		_window.draw(_renderData.rect, renderState);
		if (_renderData.ShowDirection) _window.draw(_renderData.directionSprite, renderState);
		});
}
