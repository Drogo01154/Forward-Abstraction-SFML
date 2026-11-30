#pragma once
#include <SFML/Graphics.hpp>
#include <glm/glm.hpp>
#include <SFML_Debugger/SFMLUtility.h>
#include "Forward_Abstraction/SquadManager.h"

class SquadShape {
public:
	SquadShape(TeamColours _team, float _attackRange, float _engagementRange, bool _decreaseWithHealth = true)  {
		float attackRange = glm::radians(_attackRange);
		float engagementRange = glm::radians(_engagementRange);

		decreaseWithHealth = _decreaseWithHealth;

		RangeCircle.setRadius(attackRange);
		EngagementCircle.setRadius(engagementRange);

		VisualCircle.setFillColor(SquadManager::getColour(_team));
		RangeCircle.setFillColor(RangeColour);
		EngagementCircle.setFillColor(EngagementColour);

		RangeCircle.setOrigin(sf::Vector2f(attackRange, attackRange));
		EngagementCircle.setOrigin(sf::Vector2f(engagementRange, engagementRange));
	}

	void setDead(bool _dead) { dead = _dead; }
	void setRenderAttackRadius(bool _renderAR) { renderAttackRadius = _renderAR; }
	void setRenderEngagementRadius(bool _renderER) { renderEngagementRadius = _renderER; }
	void setDecreaseWithHealth(bool _decrease) { decreaseWithHealth = _decrease; }

	void setVisualSize(const SquadState* _squadState) {
		if (!_squadState) return;

		float visualRadius = glm::radians(decreaseWithHealth 
			? _squadState->currentHP / _squadState->squadData->maxHP * _squadState->MaxSizeRadius 
			: _squadState->MaxSizeRadius
		);

		VisualCircle.setOrigin(sf::Vector2f(visualRadius, visualRadius));
		VisualCircle.setRadius(visualRadius);
	}

	void setLocation(const glm::vec2& _location) {
		sf::Vector2f location = utils::toSFML(_location);
		RangeCircle.setPosition(location);
		VisualCircle.setPosition(location);
		EngagementCircle.setPosition(location);
	}


	void render(sf::RenderWindow& window, const sf::Transform& _transform) {
		if (dead) return;
		sf::RenderStates state(_transform);
		window.draw(VisualCircle, state);
		if (renderAttackRadius) window.draw(RangeCircle, state);
		if (renderEngagementRadius) window.draw(EngagementCircle, state);
	}

protected:

	sf::CircleShape EngagementCircle;
	sf::CircleShape VisualCircle;
	sf::CircleShape RangeCircle;

	bool dead = false;
	bool renderAttackRadius = false;
	bool renderEngagementRadius = false;
	bool decreaseWithHealth = true;

	static constexpr sf::Color RangeColour = { 70, 170, 255, 45 };   
	static constexpr sf::Color EngagementColour = { 255, 80, 60, 60 };    
};