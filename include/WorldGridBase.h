#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <memory>

class WorldGridBase {
public:
	WorldGridBase() {
		if (!gridInitalised) return;
		initGrid();
	}
	WorldGridBase(float _startX, float _startY, uint32_t _gridWidth, uint32_t _gridLength, float _worldWidth, float _worldLength) {
		if (!gridInitalised) {
			startPos = glm::vec2(_startX, _startY);
			gridSize = glm::uvec2(_gridWidth, _gridLength);
			cellSize = glm::vec2(_worldWidth / _gridWidth, _worldLength / _gridLength);
		}

		initGrid();
		Instances.push_back(std::make_shared<WorldGridBase>(this));
		instanceID = Instances.size() - 1;
	}
	WorldGridBase(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize) {
		if (!gridInitalised) {
			startPos = _startPos;
			gridSize = _gridSize;
			cellSize = glm::vec2(_worldSize.x / _gridSize.x, _worldSize.y / _gridSize.y);
		}
		initGrid();
		Instances.push_back(std::make_shared<WorldGridBase>(this));
		instanceID = Instances.size() - 1;
	}

	~WorldGridBase() {
		Instances.erase(Instances.begin() + instanceID);
		for (int i = 0; i < Instances.size(); ++i) {
			Instances[i]->setID(i);
		}
	}

	virtual void changeGrid(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize) {
		for (int i = 0; i < Instances.size(); ++i) { Instances[i]->deleteGrid(); }

		startPos = _startPos;
		gridSize = _gridSize;
		cellSize = glm::vec2(_worldSize.x / _gridSize.x, _worldSize.y / _gridSize.y);

		for (int i = 0; i < Instances.size(); ++i) { Instances[i]->initGrid(); }
	}

	virtual void changeGrid(float _startX, float _startY, uint32_t _gridWidth, uint32_t _gridLength, float _worldWidth, float _worldLength) {
		
		for (int i = 0; i < Instances.size(); ++i) { Instances[i]->deleteGrid(); }

		startPos = glm::vec2(_startX, _startY);
		gridSize = glm::uvec2(_gridWidth, _gridLength);
		cellSize = glm::vec2(_worldWidth / _gridWidth, _worldLength / _gridLength);

		for (int i = 0; i < Instances.size(); ++i) { Instances[i]->initGrid(); }
		
	}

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
	inline static glm::vec2 getCenteWorldLocationFromGrid(uint32_t _x, uint32_t _y) {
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

	inline static glm::vec2 getWorldLocationFromGrid(uint32_t _x, uint32_t _y) {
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

	inline void setID(uint32_t _ID) {
		instanceID = _ID;
	}

	virtual void initGrid() = 0;
	virtual void deleteGrid() = 0;

protected:
	inline static glm::vec2 cellSize;
	inline static glm::vec2 startPos;
	inline static glm::uvec2 gridSize;
	inline static bool gridInitalised = false;
	inline static std::vector<std::shared_ptr<WorldGridBase>> Instances;
	uint32_t instanceID;
};