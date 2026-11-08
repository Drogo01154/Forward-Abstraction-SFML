#include "NavigationManager.h"
#include <queue>

void NavigationManager::createGrid(const glm::uvec2& _gridSize) {

	if (gridInitalised) return;

	WorldGridData::createGrid(_gridSize);

	runFunction([](uint8_t& _isBlocked, const glm::uvec2& _gridPos) {
		_isBlocked = false;
		});
}

const size_t* NavigationManager::AddControlPoint(const glm::vec2& _worldPos) {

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

	std::vector<size_t> costs;

	const glm::uvec2* gridSize = getGridSize();

	if (!gridSize) return;

	costs.reserve(gridSize->x * gridSize->y);

	_flowField.runFunction([&](glm::vec2& _direction, const glm::uvec2& _gridPos) {
		_direction = { 0.f, 0.f };
		costs.push_back(SIZE_MAX);
	});

	auto getFieldIndex = [gridSize](const glm::uvec2& _pos)->size_t {
		return gridSize->x * _pos.y + _pos.x;
		};

	auto indexToCell = [gridSize](size_t index)->glm::uvec2 {
		return glm::uvec2(
			index % gridSize->x,
			index / gridSize->x
		);
	};

	std::queue<glm::uvec2> costQueue;

	costQueue.push(_targetGridPos);
	costs[getFieldIndex(_targetGridPos)] = 0;

	while (!costQueue.empty()) {
		glm::uvec2 currentPos = costQueue.front();
		costQueue.pop();

		size_t index = getFieldIndex(currentPos);

		size_t activeCost = costs[index];

		for (int i = 0; i < 8; ++i) {

			const glm::vec2& dir = directionVecs[i];
			int neighbourX = currentPos.x + dir.x;
			int neighbourY = currentPos.y + dir.y;

			if ((neighbourX < 0) || (neighbourY < 0) || (neighbourX >= gridSize->x) || (neighbourY >= gridSize->y)) continue;
			glm::uvec2 neighbourPos = { neighbourX, neighbourY };
			size_t neighbourIndex = getFieldIndex(neighbourPos);
			const size_t& neighbourCost = costs[neighbourIndex];
			if ((neighbourCost == SIZE_MAX) && (*getCell(neighbourPos) == false)) {
				costQueue.emplace(neighbourPos);
				costs[neighbourIndex] = activeCost + 1;
			}
		}
	}
	
	_flowField.runFunction([&](glm::vec2& _direction, const glm::uvec2& _gridPos) {
		if (_gridPos != _targetGridPos) {
			size_t cheapest = SIZE_MAX;
			glm::uvec2 cheapestNeighbour = _gridPos;

			for (int i = 0; i < 8; ++i) {
				const glm::vec2& dir = directionVecs[i];
				int neighbourX = _gridPos.x + dir.x;
				int neighbourY = _gridPos.y + dir.y;
				if ((neighbourX < 0) || (neighbourY < 0) || (neighbourX >= gridSize->x) || (neighbourY >= gridSize->y)) continue;
				glm::uvec2 neighbourPos = { neighbourX, neighbourY };
				size_t neighbourIndex = getFieldIndex(neighbourPos);

				const size_t& neighbourCost = costs[neighbourIndex];
				if (neighbourCost < cheapest) {
					cheapest = neighbourCost;
					cheapestNeighbour = neighbourPos;
				}
			}
			
			const glm::vec2 step = glm::vec2(glm::ivec2(cheapestNeighbour) - glm::ivec2(_gridPos));
			if (step != glm::vec2(0.f))
				_direction = glm::normalize(step);
		}
	});
}

const glm::vec2* NavigationManager::getDirectionToControlPoint(size_t _pointID, const glm::vec2& _worldPos) {
	if (!isLocationWithinGrid(_worldPos) || _pointID >= controlPointData.size()) return nullptr;

	glm::uvec2 gridPos = WorldGridBase::getGridLocationFromWorld(_worldPos);

	//If cell location blocked return false
	if ((*getCell(gridPos) == true)) return nullptr;

	std::shared_ptr<ControlPointData> Data = controlPointData[_pointID];

	return Data->FlowField.getCell(gridPos);
}