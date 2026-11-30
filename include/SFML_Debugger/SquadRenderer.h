#include "SquadShape.h"
#include <vector>

class SquadManager;

class SquadRenderer {
public:
	SquadRenderer(SquadManager* _squadManager);

	void render(sf::RenderWindow& window, const sf::Transform& _viewMatrix);

	void syncSquads(bool _updateSizes);

	void deleteSquad(uint32_t _ID);


protected:
	SquadManager* m_squadManager = nullptr;

	std::vector<std::shared_ptr<SquadShape>> squadShapes;
};