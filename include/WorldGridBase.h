#pragma once
#include <glm/glm.hpp>

class WorldGridBase {
public:

	static const glm::uvec2* getGridSize() { return gridInitalised ? &gridSize : nullptr; }
	static const glm::vec2* getCellSize() { return gridInitalised ? &cellSize : nullptr; }
	static const glm::vec2* getStartPos() { return gridInitalised ? &startPos : nullptr; }
	static bool isGridInitialised() { return gridInitalised; }

	inline static bool isLocationWithinGrid(const glm::vec2& _worldPos) {
		if (!gridInitalised || (_worldPos.x < startPos.x) || (_worldPos.y < startPos.y)) return false;
		glm::uvec2 gridPos = getGridLocationFromWorld(_worldPos);
		return ((gridPos.x < gridSize.x) && (gridPos.y < gridSize.y));
	}

	inline static glm::uvec2 getGridLocationFromWorld(float _xPos, float _yPos) {
		if (!gridInitalised) return glm::uvec2(0, 0);
		return glm::uvec2(
			static_cast<unsigned int>((_xPos - startPos.x) / cellSize.x),
			static_cast<unsigned int>((_yPos - startPos.y) / cellSize.y)
		);
	}
	inline static glm::uvec2 getGridLocationFromWorld(const glm::vec2& _worldPos) {
		if (!gridInitalised) return glm::ivec2(0, 0);
		glm::vec2 posStart = _worldPos - startPos;
		return glm::ivec2(
			static_cast<unsigned int>(posStart.x / cellSize.x),
			static_cast<unsigned int>(posStart.y / cellSize.y)
		);
	}
	inline static glm::vec2 getCenteWorldLocationFromGrid(size_t _x, size_t _y) {
		if (!gridInitalised) return glm::vec2(0.f, 0.f);
		return glm::vec2(
			startPos.x + (cellSize.x * _x) + (cellSize.x / 2.f),
			startPos.y + (cellSize.y * _y) + (cellSize.y / 2.f)
		);
	}
	inline static glm::vec2 getCentreWorldLocationFromGrid(const glm::uvec2& _gridPos) {
		if (!gridInitalised) return glm::vec2(0.f, 0.f);
		return glm::vec2(
			startPos.x + (cellSize.x * _gridPos.x) + (cellSize.x / 2.f),
			startPos.y + (cellSize.y * _gridPos.y) + (cellSize.y / 2.f)
		);
	}

	inline static glm::vec2 getWorldLocationFromGrid(size_t _x, size_t _y) {
		if (!gridInitalised) return glm::vec2(0.f, 0.f);
		return glm::vec2(
			startPos.x + (cellSize.x * _x),
			startPos.y + (cellSize.y * _y)
		);
	}
	inline static glm::vec2 getWorldLocationFromGrid(const glm::uvec2& _gridPos) {
		if (!gridInitalised) return glm::vec2(0.f, 0.f);
		return glm::vec2(
			startPos.x + (cellSize.x * _gridPos.x),
			startPos.y + (cellSize.y * _gridPos.y)
		);
	}

protected:
	inline static glm::vec2 cellSize;
	inline static glm::vec2 startPos;
	inline static glm::uvec2 gridSize;
	inline static bool gridInitalised = false;
	inline static size_t dataCount = 0;
};