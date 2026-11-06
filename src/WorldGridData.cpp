#include "WorldGridData.h"

template<typename CellType>
WorldGridData<CellType>::WorldGridData() {
	createGrid();
	++dataCount;
}

template<typename CellType>
WorldGridData<CellType>::WorldGridData(float _startX, float _startY, int _gridWidth, int _gridLength, float _worldWidth, float _worldLength) {

	if(!gridInitalised) {
		startPos = glm::vec2(_startX, _startY);
		gridSize = glm::ivec2(_width, _length);
		cellSize = glm::vec2(_worldWidth / _gridWidth, _worldLength / _gridLength);
	}

	createGrid();
	++dataCount;
}

template<typename CellType>
WorldGridData<CellType>::WorldGridData(const glm::vec2& _startPos, const glm::ivec2& _gridSize, const glm::vec2& _worldSize) {
	if (!gridInitalised) {
		startPos = _startPos;
		gridSize = _gridSize;
		cellSize = glm::vec2(_worldSize.x / _gridSize.x, _worldSize.y / _gridSize.y);
	}
	createGrid();
	++dataCount;
}

template<typename CellType>
WorldGridData<CellType>::~WorldGridData() {
	for (int x = 0; x < gridSize.x; ++x) {
		delete[] grid[x];
	}
	delete[] grid;
	if (--dataCount == 0) gridInitalised = false;
}

template<typename CellType>
CellType* WorldGridData<CellType>::getCell(int _x, int _y)
{
	return ((_x >= 0) && (_y >= 0) && (_x < gridSize.x) && (_y < gridSize.y)) ? &grid[_x][_y] : nullptr;
}

template<typename CellType>
CellType* WorldGridData<CellType>::getCell(const glm::ivec2& _gridPos)
{
	return ((_gridPos.x >= 0) && (_gridPos.y >= 0) && (_gridPos.x < gridSize.x) && (_gridPos.y < gridSize.y)) ? &grid[_x][_y] : nullptr;

	return () && () && (gridPos.x < gridSize.x)
	glm::ivec2 gridPos = (_worldPos - startPos)
	return ((_worldPos.x >= 0) && (_worldPos.y >= 0) && (_worldPos.x < gridSize.x) && (_worldPos.y < gridSize.y)) ? &grid[_worldPos.x][_worldPos.y] : nullptr;
}

template<typename CellType>
void WorldGridData<CellType>::createGrid() {
	grid = new CellType * [gridSize.x];
	for (int x = 0; x < gridSize.x; ++x) {
		grid[x] = new CellType[gridSize.y];
	}
	gridInitalised = true;
}

template<typename CellType>
CellType* WorldGridData<CellType>::getCellAtWorld(float _xPos, float _yPos)
{
	glm::ivec2 gridPos = {
		static_cast<int>((_xPos - startPos.x) / cellSize.x),
		static_cast<int>((_yPos - startPos.y) / cellSize.y)
	}
	return getCell(gridPos);
}

template<typename CellType>
CellType* WorldGridData<CellType>::getCellAtWorld(const glm::vec2& _worldPos)
{
	glm::vec2 posStart = _worldPos - startPos;
	glm::ivec2 gridPos = {
		static_cast<int>(posStart.x / cellSize.x),
		static_cast<int>(posStart.y / cellSize.y)
	}
	return getCell(gridPos);
}

template<typename CellType>
glm::ivec2 WorldGridData<CellType>::getGridLocation(float _xPos, float _yPos)
{
	if (!gridInitalised) return glm::ivec2(0, 0);
	return glm::ivec2(
		static_cast<int>((_xPos - startPos.x) / cellSize.x),
		static_cast<int>((_yPos - startPos.y) / cellSize.y)
	);
}

template<typename CellType>
glm::ivec2 WorldGridData<CellType>::getGridLocation(const glm::vec2& _gridPos) {
	if (!gridInitalised) return glm::ivec2(0, 0);
	glm::vec2 posStart = _worldPos - startPos;
	return glm::ivec2(
		static_cast<int>(posStart.x / cellSize.x),
		static_cast<int>(posStart.y / cellSize.y)
	);
}

template<typename CellType>
glm::vec2 WorldGridData<CellType>::getWorldLocation(int _x, int _y)
{
	if (!gridInitalised) return glm::vec2(0.f, 0.f);
	return glm::vec2(
			startPos.x + (cellSize.x * _x) + (cellSize.x / 2.f),
			startPos.y + (cellSize.y * _y) + (cellSize.y / 2.f)
		);
}

template<typename CellType>
glm::vec2 WorldGridData<CellType>::getWorldLocation(const glm::ivec2& _gridPos)
{
	if (!gridInitalised) return glm::vec2(0.f, 0.f);
	return glm::vec2(
		startPos.x + (cellSize.x * _gridPos.x) + (cellSize.x / 2.f),
		startPos.y + (cellSize.y * _gridPos.y) + (cellSize.y / 2.f)
	);
}