#include "SFML_Debugger/ImGuiManager.h"
#include "SFML_Debugger/ForwardAbstractionDebugger.h"
#include "SFML_Debugger/ControlPointRender.h"
#include "Forward_Abstraction/ControlPointManager.h"
#include "SFML_Debugger/SquadRenderer.h"
#include "SFML_Debugger/WorldGridRender.h"
#include "SFML_Framework/ImGuiHelpers.h"



ImGuiManager::ImGuiManager(ApplicationContext* _applicationContext, ForwardAbstractionContext* _debuggerContext, ForwardAbstractionDebugger* _application) 
	: m_applicationContext(_applicationContext), m_debuggerContext(_debuggerContext), m_application(_application) {
	mode = ImGuiModes::GRIDCONTROL;
}

void ImGuiManager::ImGuiRender() {
	ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);

	ImGui::RadioButton("Saving/Loading", reinterpret_cast<int*>(&mode), static_cast<int>(ImGuiModes::FILEHANDLING));
	ImGui::RadioButton("Grid Building", reinterpret_cast<int*>(&mode), static_cast<int>(ImGuiModes::GRIDCONTROL));
	ImGui::RadioButton("Point Building", reinterpret_cast<int*>(&mode), static_cast<int>(ImGuiModes::POINTCONTROL));
	ImGui::RadioButton("Squad Building", reinterpret_cast<int*>(&mode), static_cast<int>(ImGuiModes::SQUADCONTROL));

	ImGui::Separator();

	switch (mode) {
		case ImGuiModes::GRIDCONTROL: GridControlRender(); break;
		case ImGuiModes::FILEHANDLING: FileHandleRender(); break;
		case ImGuiModes::POINTCONTROL: PointControlRender(); break;
		case ImGuiModes::SQUADCONTROL: SquadControlRender(); break;
	}
}

void ImGuiManager::FileHandleRender() {
	ImGui::Text("Save/Load Level Data");
	Instance<std::string, json> jsonInstance;

	const char* fileString = ImGuiHelp::FileSelectFunction<json>("JSON Select Function");
	if (fileString && ImGui::Button("Load Data")) {
		if (auto data = m_debuggerContext->m_jsonManager.loadFile(std::string(fileString))) {
			m_debuggerContext->m_navigationGrid->from_json((*data)["NavigationData"]);
			m_debuggerContext->m_pointManager->from_json((*data)["PointData"]);
			m_application->resyncGrid(false);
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
		input["NavigationData"] = m_debuggerContext->m_navigationGrid->to_json();
		input["PointData"] = m_debuggerContext->m_pointManager->to_json();

		m_debuggerContext->m_jsonManager.saveFile(input, name, asBSON);
	}
}

void ImGuiManager::GridControlRender() {
	if (!WorldGridBase::isGridDataSet()) return;

	ImGui::Text("Resize Grid");

	static glm::vec2 CellSize = *WorldGridBase::getCellSize();
	static glm::uvec2 gridSize = *WorldGridBase::getGridSize();
	static glm::vec2 startPos = *WorldGridBase::getStartPos();

	ImGui::SliderFloat2("CellSize", &CellSize[0], 0.1f, 10000.f);
	ImGuiHelp::SliderUnsignedN("GridSize", &gridSize[0], 2, 1, 10000);
	ImGui::DragFloat2("StartPos", &startPos[0], 0.1f);

	if (ImGui::Button("UpdateGrid")) {
		m_debuggerContext->m_pointManager->deleteAllControlPoints();
		WorldGridBase::resizeAllGrids(CellSize, startPos, gridSize);
		m_application->updateFields(true);
	}
}

void ImGuiManager::PointControlRender() {
	ImGui::Text("Edit Control Points");
	int pointIndex = -1;
	std::string tag;
	if (auto charVec = m_debuggerContext->m_pointManager->getControlPointCharVec().lock()) {
		pointIndex = ImGuiHelp::ComboSelectIndex("Control Point Select", *charVec);
		if (pointIndex < 0) return;
		tag = std::string((*charVec)[pointIndex]);
	}
	if (pointIndex < 0) return;
	if (auto point = m_debuggerContext->m_pointManager->getControlPoint(pointIndex).lock()) {
		m_debuggerContext->m_ImGuiManager->debugFieldButton(tag.c_str(), &point->FlowField);
	}
}

void ImGuiManager::SquadControlRender() {
	ImGui::Text("Edit Squads");

	std::string tag;
	if (auto charVec = m_debuggerContext->m_squadManager->getTeamCharVec()) {
		m_debuggerContext->selectedTeam = ImGuiHelp::ComboSelectIndex("Team Select", *charVec);
	}
	if (m_debuggerContext->selectedTeam < 0) return;
	if (auto charVec = m_debuggerContext->m_squadManager->getSquadCharVec(m_debuggerContext->selectedTeam)) {
		m_debuggerContext->selectedSquad = ImGuiHelp::ComboSelectIndex("Squad Select", *charVec);
		if (m_debuggerContext->selectedSquad < 0) return;
		tag = std::string((*charVec)[m_debuggerContext->selectedSquad]);
	}
}

void ImGuiManager::debugFieldButton(const char* _tag, WorldGridData<Directions>* _field) {
	bool sameField = (m_debuggerContext->selectedField && (m_debuggerContext->selectedField == _field));
	std::string  inputString = sameField
		? ("Stop Debugging")
		: ("Debug" + std::string(_tag));
	if (ImGui::Button(inputString.c_str())) {
		if (!sameField) m_debuggerContext->selectedField = _field;
		m_application->updateDebuggedField(sameField);
	}
}