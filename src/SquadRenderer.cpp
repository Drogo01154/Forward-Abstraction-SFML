#include "SFML_Debugger/SquadRenderer.h"
#include "Forward_Abstraction/SquadManager.h"

SquadRenderer::SquadRenderer(SquadManager* _squadManager) : m_squadManager(_squadManager) {

}

void SquadRenderer::render(sf::RenderWindow& window, const sf::Transform& _viewMatrix) {

}

void SquadRenderer::syncSquads(bool _updateSizes) {
	if (_updateSizes) squadShapes.clear();

	m_squadManager->forEachSquadState([&](TeamState* _state) {
		auto& squadStates = _state->squadStates;

		for (auto& state : squadStates) {
			if (_updateSizes) {
				
			}
		}
		if (_updateSizes) {
			std::shared_ptr<SquadShape> shape = std::make_shared(SquadShape(_state.))
		}
		});
}

void SquadRenderer::deleteSquad(uint32_t _ID) {
	if (_ID >= squadShapes.size()) return;
	squadShapes[_ID].reset();
	squadShapes.erase(squadShapes.begin() + _ID);
}