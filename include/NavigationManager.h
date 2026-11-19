#pragma once
#include "WorldGridData.h"
#include <unordered_map>
#include <memory>
#include <utility>
#include "ValueSerialisation.h"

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
	uint32_t owningTeam = -1;
	uint32_t capturingTeam = -1;
	uint32_t ID;
	float captureTimer;
	WorldGridData <glm::vec2> FlowField;
};

using Path = std::vector<glm::uvec2>;

using json = nlohmann::json;

class NavigationManager : public WorldGridData<uint8_t> {
public:

	NavigationManager();
	NavigationManager(float _startX, float _startY, uint32_t _gridWidth, uint32_t _gridLength, float _worldWidth, float _worldLength);
	NavigationManager(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize);

	virtual void initGrid() override;

	const uint32_t* AddControlPoint(const glm::vec2& _worldPos);

	std::weak_ptr<ControlPointData> getControlPoint(uint32_t _ID) { return (_ID < controlPointData.size()) ? controlPointData[_ID] : nullptr; }

	void generateField(WorldGridData<glm::vec2>& _flowField, const glm::uvec2& _gridPos);

	std::shared_ptr<Path> findAStarPath(const glm::uvec2& _startPos, const glm::uvec2& _endpos);

	void update(float dt);

	bool isBlocked(const glm::uvec2& _gridPos) { return *getCell(_gridPos); }
	bool isBlocked(uint32_t _xPos, uint32_t _yPos) { return *getCell(_xPos, _yPos); }

	void reset();

	const glm::vec2* getDirectionToControlPoint(uint32_t _pointID, const glm::vec2& _worldPos);

	static void setCaptureDelay(float _delay) { captureDelay = _delay; }

	json to_json();

	void from_json(const json& _json);

protected:

	struct Step { glm::uvec2 pos; uint32_t cost; };

	template<class Function>
	void forEachNeighbour(const glm::uvec2& _pos, Function&& _func) {
		const glm::uvec2* gridSize = getGridSize();
		for (int i = 0; i < 8; i++) {
			glm::ivec2 dir = directionVecs[i];
			int nx = int(_pos.x) + dir.x, ny = int(_pos.y) + dir.y;
			if (nx < 0 || ny < 0 || nx >= int(gridSize->x) || ny >= int(gridSize->y)) continue;
			if (isBlocked(nx, ny)) continue;
			bool diag = dir.x != 0 && dir.y != 0;
			if (diag && (isBlocked({ _pos.x + dir.x, _pos.y }) || isBlocked(_pos.x, _pos.y + dir.y))) continue;
			_func(Step{ { nx, ny }, diag ? 14u : 10u });
		}
	}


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