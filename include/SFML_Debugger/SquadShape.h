#include <SFML/Graphics.hpp>
#include <glm/glm.hpp>
#include <SFML_Debugger/SFMLUtility.h>
#include "Forward_Abstraction/SquadManager.h"

class SquadShape {
	SquadShape(TeamColours _team, float _attackRange, float _visualRadius, glm::vec2 _location)  {
		sf::Vector2f location = utils::toSFML(_location);
		float attackRange = glm::radians(_attackRange);
		float visualRange = glm::radians(_visualRadius);

		RangeCircle.setRadius(attackRange);
		VisualCircle.setRadius(visualRange);

		VisualCircle.setFillColor(SquadManager::getColour(_team));
		RangeCircle.setFillColor(RangeColour);

		RangeCircle.setOrigin(sf::Vector2f(attackRange, attackRange));
		VisualCircle.setOrigin(sf::Vector2f(visualRange, visualRange));

		RangeCircle.setPosition(location);
		VisualCircle.setPosition(location);
	}

	void setDead(bool _dead) { dead = _dead; }
	void setRenderAttackRadius(bool _renderAR) { renderAttackRadius = _renderAR; }

	void setLocation(const glm::vec2& _location) {
		sf::Vector2f location = utils::toSFML(_location);
		RangeCircle.setPosition(location);
		VisualCircle.setPosition(location);
	}


	void render(sf::RenderWindow& window, const sf::Transform& _transform) {
		if (dead) return;
		sf::RenderStates state(_transform);
		window.draw(VisualCircle, state);
		if (!renderAttackRadius) return;
		window.draw(RangeCircle, state);
	}

protected:

	sf::CircleShape VisualCircle;
	sf::CircleShape RangeCircle;

	bool dead = false;
	bool renderAttackRadius = false;

	static constexpr sf::Color RangeColour = { 20, 20, 20, 55 };
};