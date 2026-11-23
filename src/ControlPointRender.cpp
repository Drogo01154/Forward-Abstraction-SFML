#include "SFML_Debugger/ControlPointRender.h"
#include "Forward_Abstraction/ControlPointManager.h"
#include "SFML_Debugger/SFMLUtility.h"

ControlPointRender::ControlPointRender(ControlPointManager* _controlPointManager) : m_controlPointManager(_controlPointManager) {
	controlPointRadius = m_controlPointManager->getControlPointRadius();
}

void ControlPointRender::syncControlPoints() {
	controlPoints.clear();
	m_controlPointManager->ControlPointsForEach([this](ControlPointData* _pointData) {
		
		controlPoints.push_back(setupCommandPoint(_pointData->location));
		});
}
void ControlPointRender::addControlPoint(int32_t _id) {
	if (std::shared_ptr<ControlPointData> pointData = m_controlPointManager->getControlPoint(_id).lock()) {
		controlPoints.push_back(setupCommandPoint(pointData->location));
	}
}
void ControlPointRender::deleteControlPoint(int32_t _id) {
	if (std::shared_ptr<ControlPointData> pointData = m_controlPointManager->getControlPoint(_id).lock()) {
		controlPoints.erase(controlPoints.begin() + _id);
	}
}
void ControlPointRender::render(sf::RenderWindow& window, const sf::Transform& _viewMatrix) {
	sf::RenderStates renderState(_viewMatrix);

	for (auto& point : controlPoints) {
		window.draw(point->areaRender, renderState);
		window.draw(point->pointRender, renderState);
	}
}

std::shared_ptr<controlPointRenderable> ControlPointRender::setupCommandPoint(const glm::vec2& _location) {
	std::shared_ptr<controlPointRenderable> pointRender = std::make_shared<controlPointRenderable>();

	sf::Vector2f sfLocation = utils::toSFML(_location);

	sf::CircleShape& area = pointRender->areaRender;
	sf::CircleShape& shape = pointRender->pointRender;

	
	area.setRadius(controlPointRadius);
	area.setOrigin({ controlPointRadius, controlPointRadius });
	area.setFillColor(AREACOLOUR);
	area.setPosition(sfLocation);

	shape.setRadius(RENDERRADIUS);
	shape.setOrigin({ RENDERRADIUS, RENDERRADIUS });
	shape.setFillColor(POINTCOLOUR);
	shape.setPosition(sfLocation);
	return pointRender;
}