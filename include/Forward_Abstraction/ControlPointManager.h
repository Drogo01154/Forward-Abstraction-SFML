#pragma once

#include "NavigationManager.h"

struct ControlPointData {
	glm::vec2 location;
	glm::uvec2 gridPos;
	uint32_t owningTeam = -1;
	uint32_t capturingTeam = -1;
	uint32_t ID;
	float captureTimer;
	WorldGridData <Directions> FlowField;
};

class ControlPointManager {
	public:
		ControlPointManager(NavigationManager* _navigationManager);

		const uint32_t* addControlPoint(const glm::vec2& _worldPos);

		void deleteControlPoint(const uint32_t _id);

		void deleteAllControlPoints();

		std::weak_ptr<ControlPointData> getClosestControlPoint(const glm::vec2 _worldPos, float acceptanceDistance = 100.f);

		std::weak_ptr<ControlPointData> getControlPoint(uint32_t _ID) { return (_ID < controlPointData.size()) ? controlPointData[_ID] : nullptr; }

		void updateControlPointFields();

		const std::vector<std::shared_ptr<ControlPointData>>& getControlPointData() { return controlPointData; }

		std::weak_ptr<std::vector<const char*>> getControlPointCharVec();

		void controlPointsForEach(const std::function<void(ControlPointData*)>& _function);

		const Directions* getDirectionToControlPoint(uint32_t _pointID, const glm::vec2& _worldPos);

		static void setCaptureDelay(float _delay) { captureDelay = _delay; }

		bool sortPointsByDistance(const glm::vec2& _worldPos);
		ControlPointData* getClosestPoint(const glm::vec2& _worldPos);
		ControlPointData* getFurthestPoint(const glm::vec2& _worldPos);

		void setControlPointRadius(float _radius) { ControlPointRadius = _radius; }
		float getControlPointRadius() { return ControlPointRadius; }

		json to_json();

		void from_json(const json& _json);

	protected:
		NavigationManager* m_navigationManager;

		static inline float captureDelay = 10.f;
		static inline float ControlPointRadius = 200.f;

		std::vector<std::shared_ptr<ControlPointData>> controlPointData;
		std::vector<std::pair<float, ControlPointData*>> sortedList;
		std::shared_ptr<std::vector<const char*>> controlPointCharVec = nullptr;
		std::vector<std::string> stringVec;
};