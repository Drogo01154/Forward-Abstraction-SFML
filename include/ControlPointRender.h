#include <SFML/Graphics.hpp>
#include <memory>
#include <glm/glm.hpp> 

class ControlPointManager;

struct controlPointRenderable {
	sf::CircleShape areaRender;
	sf::CircleShape pointRender;
};

class ControlPointRender {
public:
	ControlPointRender(ControlPointManager* _controlPointManager);
	
	void syncControlPoints();
	void addControlPoint(int32_t _id);
	void deleteControlPoint(int32_t _id);
	void render(sf::RenderWindow& window, const sf::Transform& _viewMatrix);

protected:

	std::shared_ptr<controlPointRenderable> setupCommandPoint(const glm::vec2& location);

	std::vector<std::shared_ptr<controlPointRenderable>> controlPoints;

	ControlPointManager* m_controlPointManager;

	float controlPointRadius;
	
	static constexpr float RENDERRADIUS = 20.f;
	static constexpr sf::Color AREACOLOUR = sf::Color(0, 200, 0, 55.f);
	static constexpr sf::Color POINTCOLOUR = sf::Color(255, 255, 0);
};