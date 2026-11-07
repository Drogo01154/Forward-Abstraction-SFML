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
	size_t owningTeam = -1;
	size_t capturingTeam = -1;
	size_t ID;
	float captureTimer;
	WorldGridData <glm::vec2> FlowField;
};



class NavigationManager : public WorldGridData<uint8_t> {
public:

	const size_t* AddControlPoint(const glm::vec2& _worldPos);

	std::weak_ptr<ControlPointData> getControlPoint(size_t _ID) { return (_ID < controlPointData.size()) ? controlPointData[_ID] : nullptr; }

	void generateField(WorldGridData<glm::vec2>& _flowField, const glm::uvec2& _gridPos);

	void update(float dt);

	void reset();

	const glm::vec2* getDirectionToControlPoint(size_t _pointID, const glm::vec2& _worldPos);

	static void setCaptureDelay(float _delay) { captureDelay = _delay; }

protected:
	
	virtual void createGrid(const glm::uvec2& _gridSize) override;

	static constexpr glm::ivec2 directionVecs[] = {
		{0, -1}, //North 
		{1, -1}, //North East 
		{1, 0}, // East 
		{1, 1},//South East 
		{0,1},//South 
		{-1, 1},//South West 
		{-1, 0},//West 
		{-1,-1}//North West 
	};

	static inline float captureDelay = 10.f;

	std::vector<std::shared_ptr<ControlPointData>> controlPointData;
};