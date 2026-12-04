#include "Forward_Abstraction/ControlPointManager.h"
#include "Forward_Abstraction/ValueSerialisation.h"

ControlPointManager::ControlPointManager(NavigationManager* _navigationManager) : m_navigationManager(_navigationManager) {

}

void ControlPointManager::updateControlPointFields() {
	controlPointsForEach([this](ControlPointData* _data) {
		m_navigationManager->generateField(_data->FlowField, _data->gridPos);
	});
}

void ControlPointManager::controlPointsForEach(const std::function<void(ControlPointData*)>& _function) {
	for (auto& it : controlPointData) {
		_function(it.get());
	}
}

const uint32_t* ControlPointManager::addControlPoint(const glm::vec2& _worldPos) {

	if (!m_navigationManager->isLocationWithinGrid(_worldPos)) return nullptr;

	float radiusSq = ControlPointRadius * ControlPointRadius * 4;

	for (auto& POINT : controlPointData) {
		glm::vec2 diff = POINT->location - _worldPos;
		if (glm::dot(diff, diff) < radiusSq) return nullptr;
	}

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


const Directions* ControlPointManager::getDirectionToControlPoint(uint32_t _pointID, const glm::vec2& _worldPos) {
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
		stringVec.clear();
		stringVec.reserve(controlPointData.size());
		controlPointCharVec->reserve(controlPointData.size());
		for (size_t i = 0; i < controlPointData.size(); ++i) {
			std::string& added = stringVec.emplace_back("Control Point: " + std::to_string(i));
			controlPointCharVec->push_back(added.c_str());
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
		PointData->location = item["Location"].get<glm::vec2>();

		PointData->gridPos = item["GridPosition"].get<glm::uvec2>();
		PointData->owningTeam = item["OwningTeam"].get<uint32_t>();
		PointData->capturingTeam = item["capturingTeam"].get<uint32_t>();
		PointData->captureTimer = item["CaptureTimer"].get<uint32_t>();

		PointData->ID = controlPointData.size();

		m_navigationManager->generateField(PointData->FlowField, PointData->gridPos);

		controlPointData.push_back(PointData);
	}
}

bool ControlPointManager::sortPointsByDistance(const glm::vec2& _worldPos) {
	size_t dataSize = controlPointData.size();
	if (dataSize == 0) return false;

	if (sortedList.size() != dataSize) {
		sortedList.clear();
		sortedList.resize(dataSize);
	}

	auto sortIt = sortedList.begin();
	for (auto& it : controlPointData) {
		sortIt->second = it.get();
		glm::vec2 dis = _worldPos - it->location;
		sortIt->first = dis.x * dis.x + dis.y * dis.y;
		++sortIt;
	}

	std::sort(sortedList.begin(), sortedList.end(), [](const std::pair<float, ControlPointData*>& a, const std::pair<float, ControlPointData*>& b)
		{
			return a.first < b.first;
		});
	return true;
}
ControlPointData* ControlPointManager::getClosestPoint(const glm::vec2& _worldPos) {
	return sortPointsByDistance(_worldPos) ? sortedList.front().second : nullptr;
}
ControlPointData* ControlPointManager::getFurthestPoint(const glm::vec2& _worldPos) {
	return sortPointsByDistance(_worldPos) ? sortedList.back().second : nullptr;
}