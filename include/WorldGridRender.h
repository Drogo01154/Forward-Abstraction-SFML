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

	void addDirectionTexture(TextureInstance _directionTexture);

protected:
	virtual void initGrid() override;

	NavigationManager* m_NavigationManager;
	TextureInstance directionTexture;
	
};