#pragma once
#include "WorldGridData.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <ResourceManager.h>
#include <NavigationManager.h>

using TextureInstance = Instance<std::string, sf::Texture>;

class WorldGridRender : public WorldGridData<sf::RectangleShape> {
public:

	WorldGridRender();
	WorldGridRender(float _startX, float _startY, uint32_t _gridWidth, uint32_t _gridLength, float _worldWidth, float _worldLength);
	WorldGridRender(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize);

	void render(sf::RenderWindow& window, const sf::Transform& _viewMatrix);

	void updateGridBlocked(WorldGridData<uint8_t>* _blockedGrid);
	void setGridLocationBlocked(const glm::uvec2& _gridPos);
	void setGridWorldLocationBlocked(const glm::vec2& _worldPos);
	void toggleGridLocationBlocked(WorldGridData<uint8_t>* _blockedGrid, const glm::uvec2& _gridPos);
	void toggleWorldLocationBlocked(WorldGridData<uint8_t>* _blockedGrid, const glm::vec2& _worldPos);

	void addDirectionTexture(TextureInstance _directionTexture);

protected:
	virtual void initGrid() override;

	NavigationManager* m_NavigationManager;
	TextureInstance directionTexture;

	static constexpr sf::Color FREESQUARECOLOUR = sf::Color(200, 200, 200);
	static constexpr sf::Color BLOCKEDSQUARECOLOUR = sf::Color(40, 40, 40);
	static constexpr sf::Color SQUAREOUTLINECOLOUR = sf::Color(120, 120, 120);
	
};