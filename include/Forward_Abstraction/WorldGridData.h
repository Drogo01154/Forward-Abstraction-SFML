#pragma once
#include <utility>
#include "WorldGridBase.h"
#include <functional>
#include <vector>
#include <type_traits>
#include <stdexcept>

template<typename CellType>
class WorldGridData : public WorldGridBase
{
public:

	virtual CellType buildType(uint32_t _x, uint32_t _y) {
		if constexpr (std::is_default_constructible_v<CellType>) {
			return CellType();
		}
		else {
			throw std::logic_error("buildType must be overridden for this CellType");
		}
	}

	void initGrid() {
		if(!gridDataSet || gridInitialised) return;
		for (uint32_t x = 0; x < gridSize.x; ++x) {

			grid.push_back(std::vector<CellType>());
			for (uint32_t y = 0; y < gridSize.y; ++y) {
				grid[x].push_back(buildType(x, y));
			}
		}
		gridInitialised = true;
	}

	virtual void deleteGrid() {
		for (auto& row : grid) {
			row.clear();
		}
		grid.clear();
		gridInitialised = false;
	}

	WorldGridData() : WorldGridBase() {
	}
	WorldGridData(float _startX, float _startY, uint32_t _gridWidth, uint32_t _gridLength, float _worldWidth, float _worldLength)
		: WorldGridBase(_startX, _startY, _gridWidth, _gridLength, _worldWidth, _worldLength) {
	}
	WorldGridData(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize)
	: WorldGridBase(_startPos, _gridSize, _worldSize) {
	}

	inline CellType* getCell(uint32_t _x, uint32_t _y) {
		return ((_x < gridSize.x) && (_y < gridSize.y)) ? &grid[_x][_y] : nullptr;
	}

	inline CellType* getCell(const glm::uvec2& _gridPos) {
		return ((_gridPos.x < gridSize.x) && (_gridPos.y < gridSize.y)) ? &grid[_gridPos.x][_gridPos.y] : nullptr;
	}

	inline CellType* getCellAtWorld(float _xPos, float _yPos) {
		glm::uvec2 gridPos = {
		static_cast<uint32_t>((_xPos - startPos.x) / cellSize.x),
		static_cast<uint32_t>((_yPos - startPos.y) / cellSize.y)
		};
		return getCell(gridPos);
	}

	inline CellType* getCellAtWorld(const glm::vec2& _worldPos) {
		glm::vec2 posStart = _worldPos - startPos;
		glm::ivec2 gridPos = {
			static_cast<uint32_t>(posStart.x / cellSize.x),
			static_cast<uint32_t>(posStart.y / cellSize.y)
		};
		return getCell(gridPos);
	}

	inline void runFunction(const std::function<void(CellType&, const glm::uvec2&)>& _function) {
		uint32_t x = 0;
		for (auto& xIt : grid) {
			uint32_t y = 0;
			for (auto& yIt : xIt) {
				_function(yIt, glm::uvec2(x, y));
				++y;
			}
			++x;
		}
	}

	inline bool isGridInitialised() { return gridInitialised; }
protected:

	bool gridInitialised = false;

	std::vector<std::vector<CellType>> grid;
};