#include "ControlPointManager.h"
#include "ValueSerialisation.h"

ControlPointManager::ControlPointManager(NavigationManager* _navigationManager) : m_navigationManager(_navigationManager) {

}

void ControlPointManager::updateControlPointFields() {
	ControlPointsForEach([this](ControlPointData* _data) {
		m_navigationManager->generateField(_data->FlowField, _data->gridPos);
	});
}

void ControlPointManager::ControlPointsForEach(const std::function<void(ControlPointData*)>& _function) {
	for (auto& it : controlPointData) {
		_function(it.get());
	}
}

const uint32_t* ControlPointManager::AddControlPoint(const glm::vec2& _worldPos) {

	if (!m_navigationManager->isLocationWithinGrid(_worldPos)) return nullptr;

	glm::uvec2 gridPos = WorldGridBase::getGridLocationFromWorld(_worldPos);

	//If cell location blocked return false
	if ((*m_navigationManager->getCell(gridPos) == true)) return nullptr;

	std::shared_ptr<ControlPointData> PointData = std::make_shared<ControlPointData>();

	PointData->captureTimer = captureDelay;
	PointData->location = _worldPos;

	PointData->gridPos = gridPos;

	PointData->ID = controlPointData.size();

	m_navigationManager->generateField(PointData->FlowField, PointData->gridPos);

	controlPointData.push_back(PointData);

	controlPointCharVec = nullptr;

	return &PointData->ID;
}

void ControlPointManager::deleteControlPoint(const uint32_t _id) {
	if (_id >= controlPointData.size()) return;
	controlPointData.erase(controlPointData.begin() + _id);

	uint32_t i = 0;
	for (auto& it : controlPointData) {
		it->ID = i; ++i;
	}

	controlPointCharVec = nullptr;
}

void ControlPointManager::deleteAllControlPoints() {
	controlPointData.clear();
	controlPointCharVec = nullptr;
}

std::weak_ptr<ControlPointData> ControlPointManager::getClosestControlPoint(const glm::vec2 _worldPos, float acceptanceDistance) {
	std::weak_ptr<ControlPointData> closestCommandPoint;
	float acceptancedSquared = acceptanceDistance * acceptanceDistance;
	float bestDistanceSquared = acceptancedSquared;

	for (auto& it : controlPointData) {
		glm::vec2 vec = _worldPos - it->location;
		float distanceSquared = glm::dot(vec, vec);
		if (distanceSquared > bestDistanceSquared) continue;
		bestDistanceSquared = distanceSquared;
		closestCommandPoint = it;
	}

	return closestCommandPoint;

}


const glm::vec2* ControlPointManager::getDirectionToControlPoint(uint32_t _pointID, const glm::vec2& _worldPos) {
	if (!m_navigationManager->isLocationWithinGrid(_worldPos) || _pointID >= controlPointData.size()) return nullptr;

	glm::uvec2 gridPos = WorldGridBase::getGridLocationFromWorld(_worldPos);

	if ((*m_navigationManager->getCell(gridPos) == true)) return nullptr;

	std::shared_ptr<ControlPointData> Data = controlPointData[_pointID];

	return Data->FlowField.getCell(gridPos);
}

std::weak_ptr<std::vector<const char*>> ControlPointManager::getControlPointCharVec() {
	if (!controlPointCharVec) {

		controlPointCharVec = std::make_shared<std::vector<const char*>>();
		controlPointCharVec->clear();
		controlPointCharVec->reserve(controlPointData.size());
		uint32_t i = 0;
		for (auto& POINT : controlPointData) {
			controlPointCharVec->push_back("ControlPoint: " + i);
		}
	}
	return controlPointCharVec;
}

json ControlPointManager::to_json() {
	json input = nlohmann::json::array();


	uint32_t i = 0;
	for (auto& point : controlPointData) {
		nlohmann::json j;
		j["Location"] = point->location;
		j["GridPosition"] = point->gridPos;
		j["OwningTeam"] = point->owningTeam;
		j["capturingTeam"] = point->capturingTeam;
		j["CaptureTimer"] = point->captureTimer;
		input.push_back(j);
	}
	return input;
}

void ControlPointManager::from_json(const json& _json) {

	controlPointCharVec = nullptr;
	controlPointData.clear();

	controlPointData.reserve(_json.size());

	for (const auto& item : _json) {

		std::shared_ptr<ControlPointData> PointData = std::make_shared<ControlPointData>();
		PointData->location = _json["Location"].get<glm::vec2>();

		PointData->gridPos = _json["GridPosition"].get<glm::uvec2>();
		PointData->owningTeam = _json["OwningTeam"].get<uint32_t>();
		PointData->capturingTeam = _json["capturingTeam"].get<uint32_t>();
		PointData->captureTimer = _json["CaptureTimer"].get<uint32_t>();

		PointData->ID = controlPointData.size();

		m_navigationManager->generateField(PointData->FlowField, PointData->gridPos);

		controlPointData.push_back(PointData);
	}
}