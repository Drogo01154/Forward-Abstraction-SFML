#include "ForwardAbstractionDebugger.h"

void ForwardAbstractionDebugger::onInit() {
	grid = std::make_unique<WorldGridRender>(0, 0, 10, 10, 1000, 1000);

	m_cameras.addCamera();
}
void ForwardAbstractionDebugger::onUpdate(float _dt) {
	glm::vec2 dir = { 0,0 };
	if (m_input.isKeyDown(sf::Keyboard::Key::W))
		dir.y -= 1;
	if (m_input.isKeyDown(sf::Keyboard::Key::S))
		dir.y += 1;
	if (m_input.isKeyDown(sf::Keyboard::Key::A))
		dir.x -= 1;
	if (m_input.isKeyDown(sf::Keyboard::Key::D))
		dir.x += 1;

	m_cameras.getSelectedCamera()->move(dir.x, dir.y);
}
void ForwardAbstractionDebugger::onRender(const sf::Transform& _viewMatrix) {
	grid->render(*m_window, _viewMatrix);

}
void ForwardAbstractionDebugger::onImGuiRender() {
	ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
}