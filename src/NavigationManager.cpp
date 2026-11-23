#include "Forward_Abstraction/NavigationManager.h"
#include <queue>
#include "Forward_Abstraction/ValueSerialisation.h"
#include <iostream>

NavigationManager::NavigationManager() : WorldGridData() {
}
NavigationManager::NavigationManager(float _startX, float _startY, uint32_t _gridWidth, uint32_t _gridLength, float _worldWidth, float _worldLength)
	: WorldGridData(_startX, _startY, _gridWidth, _gridLength, _worldWidth, _worldLength) {
}
NavigationManager::NavigationManager(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize)
	: WorldGridData(_startPos, _gridSize, _worldSize) {
}

uint8_t NavigationManager::buildType(uint32_t _x, uint32_t _y) {
	return false;
}

void NavigationManager::generateField(WorldGridData<Directions>& _flowField, const glm::uvec2& _targetGridPos) {

	if (!_flowField.isGridInitialised()) { _flowField.initGrid(); }

	const glm::uvec2* gridSize = getGridSize();
	if (!gridSize) return;
	if (*getCell(_targetGridPos)) return; // Target is a wall

	const uint32_t gridWidth = gridSize->x, gridHeight = gridSize->y;

	auto getFieldIndex = [gridSize](const glm::uvec2& _pos)->uint32_t {
		return gridSize->x * _pos.y + _pos.x;
		};

	std::vector<uint32_t> costs(uint32_t(gridWidth) * gridHeight, UINT32_MAX);
	_flowField.runFunction([](Directions& _dir, const glm::uvec2&) { _dir = Directions::END; });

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

	_flowField.runFunction([&](Directions& _direction, const glm::uvec2& _gridPos) {
		_direction = Directions::END;
		uint32_t best = costs[getFieldIndex(_gridPos)];
		if (best == UINT32_MAX) return;
		forEachNeighbour(_gridPos, [&](Step _step) {
			uint32_t neighbourIndex = getFieldIndex(_step.pos);
			uint32_t neighbourCost = costs[neighbourIndex];
				
			if (neighbourCost < best) { 
				best = neighbourCost; 
				_direction = _step.dir; 
			}
		});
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

	std::vector<std::pair<uint32_t, Directions>> parent(
		size_t(gridWidth) * gridHeight, { UINT32_MAX, Directions::END });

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
				parent[neighbourIndex] = { index, _step.dir } ;
				open.push({ heuristic(_startPos, _endpos), startIndex });
			}
			});
	}

	if (!found) return nullptr;
	std::shared_ptr<Path> path = std::make_shared<Path>();
	for (uint32_t i = getFieldIndex(_endpos); parent[i].first != UINT32_MAX; i = parent[i].first)
		path->push_back(parent[i].second);
	std::reverse(path->begin(), path->end());
	return path;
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

	glm::uvec2 gridSize = _json["gridSize"].get<glm::uvec2>();
	glm::vec2 cellSize = _json["cellSize"].get<glm::vec2>();
	glm::vec2 startPos = _json["startPos"].get<glm::vec2>();

	WorldGridBase::resizeAllGrids(cellSize, startPos, gridSize);

	const json& grid = _json["ObstacleGrid"];

	runFunction([&grid](uint8_t& _isBlocked, const glm::uvec2& _gridPos) {
		_isBlocked = grid[_gridPos.x][_gridPos.y].get<bool>();
		});
}