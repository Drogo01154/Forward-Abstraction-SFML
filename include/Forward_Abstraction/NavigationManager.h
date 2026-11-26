#pragma once
#include "WorldGridData.h"
#include <unordered_map>
#include <memory>
#include <utility>
#include "ValueSerialisation.h"

enum  Directions : uint8_t {
	NORTH,
	NORTH_EAST,
	EAST,
	SOUTH_EAST,
	SOUTH,
	SOUTH_WEST,
	WEST,
	NORTH_WEST,
	END // Also means no direction
};

using Path = std::vector<Directions>;

using json = nlohmann::json;

class NavigationManager : public WorldGridData<uint8_t> {
public:

	NavigationManager();
	NavigationManager(float _startX, float _startY, uint32_t _gridWidth, uint32_t _gridLength, float _worldWidth, float _worldLength);
	NavigationManager(const glm::vec2& _startPos, const glm::uvec2& _gridSize, const glm::vec2& _worldSize);

	virtual uint8_t buildType(uint32_t _x, uint32_t _y) override;

	void generateField(WorldGridData<Directions>& _flowField, const glm::uvec2& _gridPos);

	std::shared_ptr<Path> findAStarPath(const glm::uvec2& _startPos, const glm::uvec2& _endpos);

	void update(float dt);

	bool isBlocked(const glm::uvec2& _gridPos) { return *getCell(_gridPos); }
	bool isBlocked(uint32_t _xPos, uint32_t _yPos) { return *getCell(_xPos, _yPos); }

	Directions getDirectionFromVec(const glm::vec2 _dir) {
		for (int i = 0; i < 8; ++i) {
			if (directionVecs[i] == glm::ivec2(_dir.x, _dir.y)) return static_cast<Directions>(i);
		}
		return Directions::END;
	}

	inline static glm::vec2 directionToVec(Directions _dir) {
		return directionUnitVecs[static_cast<uint32_t>(_dir)];
	}

	void reset();

	json to_json();

	void from_json(const json& _json);

protected:

	struct Step { 
		glm::uvec2 pos; 
		uint32_t cost; 
		Directions dir;
	};

	template<class Function>
	void forEachNeighbour(const glm::uvec2& _pos, Function&& _func) {
		const glm::uvec2* gridSize = getGridSize();
		if (!gridSize) return;
		for (int i = 0; i < 8; i++) {
			glm::ivec2 dir = directionVecs[i];
			int nx = int(_pos.x) + dir.x, ny = int(_pos.y) + dir.y;
			if (nx < 0 || ny < 0 || nx >= int(gridSize->x) || ny >= int(gridSize->y)) continue;
			if (isBlocked(nx, ny)) continue;
			bool diag = dir.x != 0 && dir.y != 0;
			const int px = int(_pos.x), py = int(_pos.y);
			if (diag && (isBlocked(nx, py) || isBlocked(px, ny))) continue;
			_func(Step{ { uint32_t(nx), uint32_t(ny) }, diag ? 14u : 10u, static_cast<Directions>(i) });
		}
	}

	inline static constexpr glm::ivec2 directionVecs[] = {
		{0, -1}, {1, -1}, {1, 0}, {1, 1}, {0,1}, {-1, 1}, {-1, 0}, {-1,-1} 
	};

	inline static constexpr float D = 0.70710678f;
	inline static constexpr glm::vec2 directionUnitVecs[9] = {
		{ 0,-1 },{ D,-D },{ 1,0 },{ D,D },{ 0,1 },{ -D,D },{ -1,0 },{ -D,-D },
		{ 0,0 }   // END
	};
};