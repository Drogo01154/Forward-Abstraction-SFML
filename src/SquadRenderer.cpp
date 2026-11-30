#include "SFML_Debugger/SquadRenderer.h"
#include "Forward_Abstraction/SquadManager.h"

SquadRenderer::SquadRenderer(SquadManager* _squadManager) : m_squadManager(_squadManager) {

}

void SquadRenderer::render(sf::RenderWindow& window, const sf::Transform& _viewMatrix) {
	for (auto& shape : squadShapes) {
		if (shape) shape->render(window, _viewMatrix);
	}
}

void SquadRenderer::syncSquads(bool _updateSizes) {
	if (_updateSizes) squadShapes.clear();

	m_squadManager->forEachSquadState([&](TeamState* _state) {
		auto& squadStates = _state->squadStates;

		if (_updateSizes) {
			for (auto& state : squadStates) {
				const SquadData* squadData = state->squadData;
				std::shared_ptr<SquadShape> shape = std::make_shared<SquadShape>(
					squadData->team->colour, 
					squadData->attackRadius, 
					squadData->engagementRadius, 
					squadData->sizeDecreaseWithHealth);
				shape->setDead(state->dead);
				shape->setLocation(state->currentLocation);
				shape->setVisualSize(state.get());
				squadShapes.emplace_back(shape);
			}
		} else {
			auto shapeIt = squadShapes.begin();
			for (auto& state : squadStates) {
				SquadShape* shape = shapeIt->get();
				shape->setDead(state->dead);
				shape->setLocation(state->currentLocation);
				shape->setVisualSize(state.get());
			}
		}
	});	
}

void SquadRenderer::deleteSquad(uint32_t _ID) {
	if (_ID >= squadShapes.size()) return;
	squadShapes[_ID].reset();
	squadShapes.erase(squadShapes.begin() + _ID);
}