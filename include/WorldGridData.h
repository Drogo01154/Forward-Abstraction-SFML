#pragma once
#include <utility>
#include <glm/glm.hpp>
#include <functional>

template<typename CellType>
class WorldGridData
{
public:
	WorldGridData();
	WorldGridData(float _startX, float _startY, int _gridWidth, int _gridLength, float _worldWidth, float _worldLength);
	WorldGridData(const glm::vec2& _startPos, const glm::ivec2& _gridSize, const glm::vec2& _worldSize);

	~WorldGridData();

	CellType* getCell(int _x, int _y);

	CellType* getCell(const glm::ivec2& _gridPos);

	CellType* getCellAtWorld(float _XPos, float _yPos);
	CellType* getCellAtWorld(const glm::vec2& _worldPos);

	static glm::ivec2 getGridLocation(float _xPos, float _yPos);
	static glm::ivec2 getGridLocation(const glm::vec2& _worldPos);
	static glm::vec2 getWorldLocation(int x, int y);
	static glm::vec2 getWorldLocation(const glm::ivec2& _gridPos);

	static const glm::ivec2* getGridSize() { return gridInitalised ? &gridSize : nullptr };
	static const glm::vec2* getCellSize() { return gridInitalised ? &cellSize : nullptr };
	static const glm::vec2* getStartPos() { return gridInitialised ? &startPos : nullptr };
	static bool isGridInitialised() { return gridInitalised; }

	void RunFunction(std::function<()>)
protected:

	void createGrid();

	inline static glm::ivec2 gridSize;
	inline static glm::vec2 cellSize;
	inline static glm::vec2 startPos;
	inline static bool gridInitalised = false;
	inline static size_t dataCount = 0;

	CellType** grid;
};