#pragma once
#include "WorldGridData.h"
#include <unordered_map>
#include <memory>
#include <utility>

enum Directions {
	NORTH,
	NORTH_EAST,
	EAST,
	SOUTH_EAST,
	SOUTH,
	SOUTH_WEST,
	WEST,
	NORTH_WEST,
};

struct ControlPointData {
	glm::vec2 location;
	glm::uvec2 gridPos;
	int owningTeam = -1;
	float captureTimer;
	WorldGridData <std::pair<Directions, size_t>> FlowField;
};



class NavigationManager : public WorldGridData<bool> {
public:

	size_t AddControlPoint(const glm::vec2& _worldPos);

	ControlPointData* getControlPoint

protected:
	
	static float captureDelay;

	std::vector<std::shared_ptr<ControlPointData>> controlPointData;
};