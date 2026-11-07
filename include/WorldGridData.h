#pragma once
#include <utility>
#include "WorldGridBase.h"
#include <functional>
#include <vector>

template<typename CellType>
class WorldGridData : public WorldGridBase
{
public:
	WorldGridData() {
		if (!gridInitalised) return;
		createGrid(gridSize);
		++dataCount;
	}
	WorldGridData(float _startX, float _startY, size_t _gridWidth, size_t _gridLength, float _worldWidth, float _worldLength) {
		if (!gridInitalised) {
			startPos = glm::vec2(_startX, _startY);
			gridSize = glm::uvec2(_gridWidth, _gridLength);
			cellSize = glm::vec2(_worldWidth / _gridWidth, _worldLength / _gridLength);
		}

		createGrid(gridSize);
		++dataCount;
	}
	WorldGridData(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize) {
		if (!gridInitalised) {
			startPos = _startPos;
			gridSize = _gridSize;
			cellSize = glm::vec2(_worldSize.x / _gridSize.x, _worldSize.y / _gridSize.y);
		}
		createGrid(gridSize);
		++dataCount;
	}


	~WorldGridData() {
		if (--dataCount == 0) gridInitalised = false;
	}

	CellType* getCell(size_t _x, size_t _y) {
		return ((_x < gridSize.x) && (_y < gridSize.y)) ? &grid[_x][_y] : nullptr;
	}

	CellType* getCell(const glm::uvec2& _gridPos) {
		return ((_gridPos.x < gridSize.x) && (_gridPos.y < gridSize.y)) ? &grid[_gridPos.x][_gridPos.y] : nullptr;
	}

	CellType* getCellAtWorld(float _xPos, float _yPos) {
		glm::uvec2 gridPos = {
		static_cast<size_t>((_xPos - startPos.x) / cellSize.x),
		static_cast<size_t>((_yPos - startPos.y) / cellSize.y)
		};
		return getCell(gridPos);
	}

	CellType* getCellAtWorld(const glm::vec2& _worldPos) {
		glm::vec2 posStart = _worldPos - startPos;
		glm::ivec2 gridPos = {
			static_cast<size_t>(posStart.x / cellSize.x),
			static_cast<size_t>(posStart.y / cellSize.y)
		};
		return getCell(gridPos);
	}

	void runFunction(const std::function<void(CellType&, const glm::uvec2&)>& _function) {
		size_t x = 0;
		for (auto& xIt : grid) {
			size_t y = 0;
			for (auto& yIt : xIt) {
				_function(yIt, glm::uvec2(x, y));
				++y;
			}
			++x;
		}
	}
protected:

	virtual void createGrid(const glm::uvec2& _gridSize) {
		if (gridInitalised) return;
		for (size_t x = 0; x < _gridSize.x; ++x) {

			grid.push_back(std::vector<CellType>());
			for (size_t y = 0; y < gridSize.y; ++y) {
				grid[x].push_back(CellType());
			}
		}
		gridInitalised = true;
	}

	std::vector<std::vector<CellType>> grid;
};