#include <SFML/Graphics.hpp>
#include <glm/glm.hpp>
#include <SFML_Debugger/SFMLUtility.h>

enum class teams : uint8_t {
	RED,
	BLUE,
	END
};

class SquadShape {
	SquadShape(teams _team, float _radius, glm::vec2 _location, float _FOVDegrees, uint32_t _segments) : FOVCone(sf::PrimitiveType::TriangleFan) {
		if (_segments == 0 || _team >= teams::END) return;
		sf::Vector2f location = utils::toSFML(_location);
		float fov = glm::radians(_FOVDegrees);
		float start = -fov * 0.5f;
		const float sweep = fov / float(_segments);

		FOVCone.append({ location , wedgeColour });

		for (int i = 0; i < _segments; ++i) {
			const float angle = start + sweep * float(i);
			FOVCone.append({ location - sf::Vector2f(std::cos(angle) * _radius, std::sin(angle) * _radius), wedgeColour });
		}
		sphere.setRadius(_radius);
		sphere.setOrigin({ _radius, _radius });
		sphere.setPosition(location);
		sphere.setFillColor(teamColours[static_cast<int>(_team)]);
	}


	void render(sf::RenderWindow& window, const sf::Transform& _transform) {
		sf::RenderStates state(_transform);
		window.draw(sphere, state);
		window.draw(FOVCone, state);
	}

protected:

	sf::VertexArray FOVCone;
	sf::CircleShape sphere;

	static constexpr sf::Color teamColours[] = {
		{ 255, 0, 0 },
		{ 0, 0, 255 }
	};

	static constexpr sf::Color wedgeColour = { 20, 20, 20, 55 };
};