#include "NavigationManager.h"
#include <queue>
#include "ValueSerialisation.h"
#include <iostream>

NavigationManager::NavigationManager() : WorldGridData() {
}
NavigationManager::NavigationManager(float _startX, float _startY, uint32_t _gridWidth, uint32_t _gridLength, float _worldWidth, float _worldLength)
	: WorldGridData(_startX, _startY, _gridWidth, _gridLength, _worldWidth, _worldLength) {
}
NavigationManager::NavigationManager(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize)
	: WorldGridData(_startPos, _gridSize, _worldSize) {
}

void NavigationManager::initGrid() {
	if (!gridInitalised) return;
	WorldGridData::initGrid();
	runFunction([](uint8_t& _isBlocked, const glm::uvec2& _gridPos) {
		_isBlocked = false;
		});
}

const uint32_t* NavigationManager::AddControlPoint(const glm::vec2& _worldPos) {

	if (!isLocationWithinGrid(_worldPos)) return nullptr;

	glm::uvec2 gridPos = WorldGridBase::getGridLocationFromWorld(_worldPos);

	//If cell location blocked return false
	if ((*getCell(gridPos) == true)) return nullptr;

	std::shared_ptr<ControlPointData> PointData = std::make_shared<ControlPointData>();

	PointData->captureTimer = captureDelay;
	PointData->location = _worldPos;

	PointData->gridPos = gridPos;

	PointData->ID = controlPointData.size();

	generateField(PointData->FlowField, PointData->gridPos);
	
	controlPointData.push_back(PointData);
	
	return &PointData->ID;
}

void NavigationManager::generateField(WorldGridData<glm::vec2>& _flowField, const glm::uvec2& _targetGridPos) {

	const glm::uvec2* gridSize = getGridSize();
	if (!gridSize) return;
	if (*getCell(_targetGridPos)) return; // Target is a wall

	const uint32_t gridWidth = gridSize->x, gridHeight = gridSize->y;

	auto getFieldIndex = [gridSize](const glm::uvec2& _pos)->uint32_t {
		return gridSize->x * _pos.y + _pos.x;
		};

	std::vector<uint32_t> costs(uint32_t(gridWidth) * gridHeight, UINT32_MAX);
	_flowField.runFunction([](glm::vec2& _dir, const glm::uvec2&) { _dir = { 0.f, 0.f }; });

	using Entry = std::pair<uint32_t, uint32_t>;        // (cost, index)

	std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;

	uint32_t startIndex = getFieldIndex(_targetGridPos);
	costs[startIndex] = 0;
	open.push({ 0, startIndex });

	while (!open.empty()) {
		auto [cost, index] = open.top();
		open.pop();

		if (cost > costs[index]) continue;

		glm::uvec2 pos{ index % gridWidth, index / gridWidth };

		forEachNeighbour(pos, [&](Step _step) {
			uint32_t neighbourCost = cost + _step.cost;
			uint32_t neighbourIndex = getFieldIndex(_step.pos);

			if (neighbourCost < costs[neighbourIndex]) {
				costs[neighbourIndex] = neighbourCost;
				open.push({ neighbourCost, neighbourIndex });
			}
		});
	}

	_flowField.runFunction([&](glm::vec2& _direction, const glm::uvec2& _gridPos) {
		uint32_t best = costs[getFieldIndex(_gridPos)];
		if (best == UINT32_MAX) return;
		glm::ivec2 bestStep{ 0, 0 };
		forEachNeighbour(_gridPos, [&](Step _step) {
			uint32_t neighbourIndex = getFieldIndex(_step.pos);
			uint32_t neighbourCost = costs[neighbourIndex];
				

			if (neighbourCost < best) { best = neighbourCost; bestStep = glm::ivec2(_step.pos) - glm::ivec2(_gridPos); }
			});
		if(bestStep != glm::ivec2(0)) {
			_direction = glm::normalize(glm::vec2(bestStep));
		}
	});
}

std::shared_ptr<Path> NavigationManager::findAStarPath(const glm::uvec2& _startPos, const glm::uvec2& _endpos) {

	const glm::uvec2* gridSize = getGridSize();
	if (!gridSize || *getCell(_startPos)) return nullptr;

	const uint32_t gridWidth = gridSize->x, gridHeight = gridSize->y;

	auto getFieldIndex = [gridSize](const glm::uvec2& _pos)->uint32_t {
		return gridSize->x * _pos.y + _pos.x;
		};

	auto heuristic = [](const glm::uvec2 & _a, const glm::uvec2 & _b) -> uint32_t {
		uint32_t dx = _a.x > _b.x ? _a.x - _b.x : _b.x - _a.x;
		uint32_t dy = _a.y > _b.y ? _a.y - _b.y : _b.y - _a.y;
		return 10 * (dx + dy) - (6 * (std::min)(dx, dy));
	};

	std::vector<uint32_t> costs(uint32_t(gridWidth) * gridHeight, UINT32_MAX);

	using Entry = std::pair<uint32_t, uint32_t>;

	std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;

	uint32_t startIndex = getFieldIndex(_startPos);
	costs[startIndex] = 0;
	open.push({ 0, heuristic(_startPos, _endpos) });

	std::vector<uint32_t> parent(size_t(gridWidth) * gridHeight, UINT32_MAX);

	bool found = false;

	while (!open.empty()) {
		auto [f, index] = open.top();
		open.pop();

		glm::uvec2 pos{ index % gridWidth, index / gridWidth };
		uint32_t g = costs[index];

		if (f > g + heuristic(pos, _endpos)) continue;

		if (pos == _endpos) {
			found = true; break;
		}

		forEachNeighbour(pos, [&](Step _step) {
			uint32_t neighbourG = g + _step.cost;
			uint32_t neighbourIndex = getFieldIndex(_step.pos);

			if (neighbourG < costs[neighbourIndex]) {
				costs[neighbourIndex] = neighbourG;
				parent[neighbourIndex] = index;
				open.push({ neighbourG + heuristic(_step.pos, _endpos), neighbourIndex});
			}
			});
	}

	if (!found) return nullptr;
	std::shared_ptr<Path> path = std::make_shared<Path>();
	for (uint32_t i = getFieldIndex(_endpos); i != UINT32_MAX; i = parent[i])
		path->push_back({ i % gridWidth, i / gridWidth });
	std::reverse(path->begin(), path->end());
	return path;
}

const glm::vec2* NavigationManager::getDirectionToControlPoint(uint32_t _pointID, const glm::vec2& _worldPos) {
	if (!isLocationWithinGrid(_worldPos) || _pointID >= controlPointData.size()) return nullptr;

	glm::uvec2 gridPos = WorldGridBase::getGridLocationFromWorld(_worldPos);

	if ((*getCell(gridPos) == true)) return nullptr;

	std::shared_ptr<ControlPointData> Data = controlPointData[_pointID];

	return Data->FlowField.getCell(gridPos);
}

json NavigationManager::to_json() {
	json input = nlohmann::json::object();


	input["gridSize"] = gridSize;
	input["startPos"] = startPos;
	input["cellSize"] = cellSize;

	json& grid = input["ObstacleGrid"];
	grid = nlohmann::json::array();
	grid.get_ref<json::array_t&>().resize(gridSize.x);
	for (uint32_t i = 0; i < gridSize.x; ++i) {
		grid[i] = nlohmann::json::array();
		grid[i].get_ref<json::array_t&>().resize(gridSize.y);
	}


	runFunction([&grid](uint8_t& _isBlocked, const glm::uvec2& _gridPos) {
		grid[_gridPos.x][_gridPos.y] = (_isBlocked != 0);
		});
	return input;
}

void NavigationManager::from_json(const json& _json) {

	WorldGridBase::resizeAllGrids(_json["cellSize"].get<glm::vec2>(), _json["startPos"].get<glm::vec2>(), _json["gridSize"].get<glm::uvec2>());

	const json& grid = _json["ObstacleGrid"];

	runFunction([&grid](uint8_t& _isBlocked, const glm::uvec2& _gridPos) {
		_isBlocked = grid[_gridPos.x][_gridPos.y].get<bool>();
		});

}