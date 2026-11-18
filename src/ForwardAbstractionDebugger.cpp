#include "ForwardAbstractionDebugger.h"
#include "ImGuiHelpers.h"

void ForwardAbstractionDebugger::onInit() {

	//Make sure anything loading files runs after this and anything that allocated a resource manager does so before
	FileHandler::LocateFilesInFolder(L"./res");

	m_navigationGrid = std::make_unique<NavigationManager>(0, 0, 10, 10, 1000, 1000);
	m_renderGrid = std::make_unique<WorldGridRender>();

	m_mouse = std::make_unique<Mouse>(&m_textureManager, &m_input, m_window.get());
	m_cameras.addCamera();
}
void ForwardAbstractionDebugger::onUpdate(float _dt) {
	glm::vec2 dir = { 0,0 };
	if (m_input.isKeyDown(sf::Keyboard::Key::W))
		dir.y -= _dt;
	if (m_input.isKeyDown(sf::Keyboard::Key::S))
		dir.y += _dt;
	if (m_input.isKeyDown(sf::Keyboard::Key::A))
		dir.x -= _dt;
	if (m_input.isKeyDown(sf::Keyboard::Key::D))
		dir.x += _dt;

	if (m_input.isMouseButtonPressed(sf::Mouse::Button::Left)) {
		sf::Vector2i mousePos = m_input.getMousePos();
		glm::vec2 worldPos = { mousePos.x, mousePos.y };
		if (m_cameras.isCamera()) {
			worldPos = m_cameras.getSelectedCamera()->screenToWorld(worldPos);
		}
		m_renderGrid->toggleWorldLocationBlocked(m_navigationGrid.get(), worldPos);
	}

	m_cameras.getSelectedCamera()->move(dir.x, dir.y);

	m_mouse->updatePosition();
}
void ForwardAbstractionDebugger::onRender(const sf::Transform& _viewMatrix) {
	m_renderGrid->render(*m_window, _viewMatrix);
	m_mouse->render(*m_window);

}
void ForwardAbstractionDebugger::onImGuiRender() {
	ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);

	static glm::vec3 vec = { 0, 0, 0 };

	//ImGuiVec3Slider("TestVec", vec, 0.f, 100.f);

}