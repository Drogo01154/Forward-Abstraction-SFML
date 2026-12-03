#include "SFML_Debugger/ForwardAbstractionDebugger.h"
#include "SFML_Framework/ImGuiHelpers.h"

void ForwardAbstractionDebugger::onInit() {
	//Make sure folders exist
	FileHandler::VerifyFolderExists("res/levelData/");


	//Make sure anything loading files runs after this and anything that allocated a resource manager does so before
	FileHandler::LocateFilesInFolder(L"./res");

	m_navigationGrid = std::make_unique<NavigationManager>(0, 0, 10, 10, 1000, 1000);
	m_navigationGrid->initGrid();
	m_renderGrid = std::make_unique<WorldGridRender>(m_navigationGrid.get(), &m_textureManager);
	m_renderGrid->initGrid();
	m_pointManager = std::make_unique<ControlPointManager>(m_navigationGrid.get());
	m_pointRender = std::make_unique<ControlPointRender>(m_pointManager.get());
	m_squadManager = std::make_unique<SquadManager>(m_navigationGrid.get(), m_pointManager.get());
	m_squadRender = std::make_unique<SquadRenderer>(m_squadManager.get());

	m_mouse = std::make_unique<Mouse>(&m_textureManager, &m_input, m_window.get());
	m_cameras.addCamera();

	ImGuiMode = ImGuiModes::GRIDCONTROL;
}
void ForwardAbstractionDebugger::onUpdate(float _dt) {
	if (Camera2D* camera = m_cameras.getSelectedCamera()) {
		glm::vec2 dir = { 0,0 };
		if (m_input.isKeyDown(sf::Keyboard::Key::W))
			dir.y -= _dt;
		if (m_input.isKeyDown(sf::Keyboard::Key::S))
			dir.y += _dt;
		if (m_input.isKeyDown(sf::Keyboard::Key::A))
			dir.x -= _dt;
		if (m_input.isKeyDown(sf::Keyboard::Key::D))
			dir.x += _dt;

		camera->move(dir);
		camera->addZoom(m_input.getMouseWheelDelta() * _dt);
	}
	

	if (m_input.isMouseButtonPressed(sf::Mouse::Button::Left)) {
		sf::Vector2i mousePos = m_input.getMousePos();
		glm::vec2 worldPos = { mousePos.x, mousePos.y };
		if (m_cameras.isCamera()) {
			worldPos = m_cameras.getSelectedCamera()->screenToWorld(worldPos);
		}
		switch (ImGuiMode) {
		case ImGuiModes::GRIDCONTROL:	
			m_renderGrid->toggleWorldLocationBlocked(worldPos);
			resyncGrid(false);
			break;
		case ImGuiModes::POINTCONTROL:
			if (const uint32_t* pointID = m_pointManager->AddControlPoint(worldPos))
				m_pointRender->addControlPoint(*pointID);
			break;
		}
		
	}

	if (m_input.isMouseButtonPressed(sf::Mouse::Button::Right)) {
		sf::Vector2i mousePos = m_input.getMousePos();
		glm::vec2 worldPos = { mousePos.x, mousePos.y };
		if (m_cameras.isCamera()) {
			worldPos = m_cameras.getSelectedCamera()->screenToWorld(worldPos);
		}
		switch (ImGuiMode) {
		case ImGuiModes::POINTCONTROL: {
				if (std::shared_ptr<ControlPointData> ptr = m_pointManager->getClosestControlPoint(worldPos, m_pointManager->getControlPointRadius()).lock()) {
					if (&ptr->FlowField == selectedField) UpdateDebuggedField(true);
					m_pointRender->deleteControlPoint(ptr->ID);
					m_pointManager->deleteControlPoint(ptr->ID);
				}
			}
			break;
		}
	}

	m_mouse->updatePosition();
}
void ForwardAbstractionDebugger::onRender(const sf::Transform& _viewMatrix) {
	
	m_renderGrid->render(*m_window, _viewMatrix);
	m_pointRender->render(*m_window, _viewMatrix);
	m_squadRender->render(*m_window, _viewMatrix);

	m_mouse->render(*m_window);
}
void ForwardAbstractionDebugger::onImGuiRender() {
	ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);

	ImGui::RadioButton("Saving/Loading", reinterpret_cast<int*>(&ImGuiMode), static_cast<int>(ImGuiModes::FILEHANDLING));
	ImGui::RadioButton("Grid Building", reinterpret_cast<int*>(&ImGuiMode), static_cast<int>(ImGuiModes::GRIDCONTROL));
	ImGui::RadioButton("Point Building", reinterpret_cast<int*>(&ImGuiMode), static_cast<int>(ImGuiModes::POINTCONTROL));
	ImGui::RadioButton("Squad Building", reinterpret_cast<int*>(&ImGuiMode), static_cast<int>(ImGuiModes::SQUADCONTROL));

	ImGui::Separator();

	switch (ImGuiMode) {
		case ImGuiModes::GRIDCONTROL: {
			if (!WorldGridBase::isGridDataSet()) break;

			ImGui::Text("Resize Grid");

			static glm::vec2 CellSize = *WorldGridBase::getCellSize();
			static glm::uvec2 gridSize = *WorldGridBase::getGridSize();
			static glm::vec2 startPos = *WorldGridBase::getStartPos();

			ImGui::SliderFloat2("CellSize", &CellSize[0], 0.1f, 10000.f);
			ImGuiHelp::SliderUnsignedN("GridSize", &gridSize[0], 2, 1, 10000);
			ImGui::DragFloat2("StartPos", &startPos[0], 0.1f);

			if (ImGui::Button("UpdateGrid")) {
				m_pointManager->deleteAllControlPoints();
				WorldGridBase::resizeAllGrids(CellSize, startPos, gridSize);
				UpdateFields(true);
			}

		}
		break;
		case ImGuiModes::FILEHANDLING: {

			ImGui::Text("Save/Load Level Data");
			Instance<std::string, json> jsonInstance;

			const char* fileString = ImGuiHelp::FileSelectFunction<json>("JSON Select Function");
			if (fileString && ImGui::Button("Load Data")) {
				if (auto data = m_jsonManager.loadFile(std::string(fileString))) {
					m_navigationGrid->from_json((*data)["NavigationData"]);
					m_pointManager->from_json((*data)["PointData"]);
					resyncGrid(false);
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

				json input;
				input["NavigationData"] = m_navigationGrid->to_json();
				input["PointData"] = m_pointManager->to_json();

				m_jsonManager.saveFile(input, name, asBSON);
			}
		}
		break;
		case ImGuiModes::POINTCONTROL: {

			ImGui::Text("Edit Control Points");
			int pointIndex = -1;
			std::string tag;
			if (auto charVec = m_pointManager->getControlPointCharVec().lock()) {
				pointIndex = ImGuiHelp::ComboSelectIndex("Control Point Select", *charVec);
				if (pointIndex < 0) break;
				tag = std::string((*charVec)[pointIndex]);
			}
			if (pointIndex < 0) break;
			if (auto point = m_pointManager->getControlPoint(pointIndex).lock()) {
				DebugFieldButton(tag.c_str(), &point->FlowField);
			}
		}
		break;
		case ImGuiModes::SQUADCONTROL: {
			ImGui::Text("Edit Squads");

			int teamIndex = -1;
			int squadIndex = -1;
			std::string tag;
			if (auto charVec = m_squadManager->getTeamCharVec()) {
				teamIndex = ImGuiHelp::ComboSelectIndex("Team Select", *charVec);
			}
			if (teamIndex < 0) break;
			if (auto charVec = m_squadManager->getSquadCharVec(teamIndex)) {
				squadIndex = ImGuiHelp::ComboSelectIndex("Squad Select", *charVec);
				if (squadIndex < 0) break;
				tag = std::string((*charVec)[squadIndex]);
			}
		}
	}

	
}

void ForwardAbstractionDebugger::resyncGrid(bool _regenFields) {
	UpdateFields(false);
	m_renderGrid->updateGridBlocked();
	m_pointRender->syncControlPoints();
}

void ForwardAbstractionDebugger::UpdateFields(bool stopDebugging) {
	m_pointManager->updateControlPointFields();
	UpdateDebuggedField(stopDebugging);
}

void ForwardAbstractionDebugger::UpdateDebuggedField(bool stopDebugging) {
	if (stopDebugging) selectedField = nullptr;
	if (!selectedField) m_renderGrid->ResetPathField();
	else  m_renderGrid->DebugPathField(*selectedField);
}
void ForwardAbstractionDebugger::DebugFieldButton(const char* _tag, WorldGridData<Directions>* _field) {
	bool sameField = (selectedField && (selectedField == _field));
	std::string  inputString = sameField
		? ("Stop Debugging")
		: ("Debug" + std::string(_tag));
	if (ImGui::Button(inputString.c_str())) {
		if(!sameField) selectedField = _field;
		UpdateDebuggedField(sameField);
	}
}