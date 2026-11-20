#include "ForwardAbstractionDebugger.h"
#include "ImGuiHelpers.h"

void ForwardAbstractionDebugger::onInit() {

	//Make sure anything loading files runs after this and anything that allocated a resource manager does so before
	FileHandler::LocateFilesInFolder(L"./res");

	m_navigationGrid = std::make_unique<NavigationManager>(0, 0, 10, 10, 1000, 1000);
	m_navigationGrid->initGrid();
	m_renderGrid = std::make_unique<WorldGridRender>(m_navigationGrid.get());
	m_renderGrid->initGrid();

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
		m_renderGrid->toggleWorldLocationBlocked(worldPos);
	}

	m_cameras.getSelectedCamera()->move(dir);

	m_mouse->updatePosition();
}
void ForwardAbstractionDebugger::onRender(const sf::Transform& _viewMatrix) {
	m_renderGrid->render(*m_window, _viewMatrix);
	m_mouse->render(*m_window);

}
void ForwardAbstractionDebugger::onImGuiRender() {
	ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);



	Instance<std::string, json> jsonInstance;

	const char* fileString = ImGuiHelp::FileSelectFunction<json>("JSON Select Function");
	if (fileString && ImGui::Button("Load Data")) {
		if (auto data = m_jsonManager.loadFile(std::string(fileString))) {
			m_navigationGrid->from_json(*data);
			m_renderGrid->updateGridBlocked();
		}
	}

	static bool asBSON = false; 
	std::string label = std::string("Save as ") + (asBSON ? "BSON" : "JSON");
	if (ImGui::Button(label.c_str())) {
		asBSON = !asBSON;
	}

	ImGuiHelp::Buffer256& buffer = ImGuiHelp::InputName("LevelName ##");
	ImGui::SameLine();
	if (ImGui::Button("Save Level")) {
		std::string name = buffer.data;
		if (name.empty()) return;
		std::string extension = asBSON ? ".bson" : ".json";
		std::wstring inputPath = L"res/levelData/" + Converters::convert_to_wstring(name + extension);
		if (!FileHandler::DoesFileExist<json>(name)) {
			if (!FileHandler::addFile<json>(name, inputPath, extension))
				throw std::runtime_error("Error: Cannot add filename " + name);
		}
		
		m_jsonManager.saveFile(m_navigationGrid->to_json(), name, asBSON);
	}
}