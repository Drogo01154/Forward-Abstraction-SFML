#include "ForwardAbstractionDebugger.h"

void ForwardAbstractionDebugger::onInit() {

	//Make sure anything loading files runs after this and anything that allocated a resource manager does so before
	FileHandler::LocateFilesInFolder(L"./res");

	m_renderGrid = std::make_unique<WorldGridRender>(0, 0, 10, 10, 1000, 1000);

	m_mouse = std::make_unique<Mouse>(&m_textureManager, &m_input, m_window.get());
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

	m_mouse->updatePosition();
}
void ForwardAbstractionDebugger::onRender(const sf::Transform& _viewMatrix) {
	m_renderGrid->render(*m_window, _viewMatrix);
	m_mouse->render(*m_window);

}
void ForwardAbstractionDebugger::onImGuiRender() {
	ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
}