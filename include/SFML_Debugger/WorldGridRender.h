#pragma once
#include "Forward_Abstraction/WorldGridData.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <Core/ResourceManager.h>
#include <Forward_Abstraction/NavigationManager.h>
#include <utility>

using TextureInstance = Instance<std::string, sf::Texture>;

struct RenderableData {
	sf::RectangleShape rect;
	bool ShowDirection = false;
	sf::Sprite directionSprite;

	explicit RenderableData(const sf::Texture& tex) : directionSprite(tex) {}
};

class WorldGridRender : public WorldGridData<RenderableData> {
public:

	WorldGridRender();
	WorldGridRender(NavigationManager* _navigationManager, ResourceManager<sf::Texture>* _textureManager);
	WorldGridRender(float _startX, float _startY, uint32_t _gridWidth, uint32_t _gridLength, float _worldWidth, float _worldLength) = delete;
	WorldGridRender(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize) = delete;

	void render(sf::RenderWindow& window, const sf::Transform& _viewMatrix);

	virtual RenderableData buildType(uint32_t _x, uint32_t _y) override;

	void updateGridBlocked();
	void setGridLocationBlocked(const glm::uvec2& _gridPos);
	void setGridWorldLocationBlocked(const glm::vec2& _worldPos);
	void toggleGridLocationBlocked(const glm::uvec2& _gridPos);
	void toggleWorldLocationBlocked(const glm::vec2& _worldPos);

	void DebugPathField(WorldGridData<Directions>& _flowField);
	void ResetPathField();

protected:
	
	void applyBlocked(RenderableData& _r, uint8_t& _c, bool _blocked);

	NavigationManager* m_NavigationManager = nullptr;
	TextureInstance directionTexture;

	static constexpr sf::Color FREESQUARECOLOUR = sf::Color(200, 200, 200);
	static constexpr sf::Color BLOCKEDSQUARECOLOUR = sf::Color(40, 40, 40);
	static constexpr sf::Color SQUAREOUTLINECOLOUR = sf::Color(120, 120, 120);
	static constexpr int DIRECTIONTILESIZE = 64;
	static constexpr int DIRECTIONATLASCOLUMNS = 4;
	
};