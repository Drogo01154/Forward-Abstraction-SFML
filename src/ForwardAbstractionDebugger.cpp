#include "SFML_Debugger/ForwardAbstractionDebugger.h"
#include "Forward_Abstraction/NavigationManager.h"
#include "SFML_Debugger/WorldGridRender.h"
#include "SFML_Debugger/ImGuiManager.h"
#include "SFML_Debugger/ControlPointRender.h"
#include "Forward_Abstraction/ControlPointManager.h"
#include "SFML_Debugger/SquadRenderer.h"

ForwardAbstractionContext::ForwardAbstractionContext() = default;
ForwardAbstractionContext::~ForwardAbstractionContext() = default;

void ForwardAbstractionDebugger::onInit() {
	//Make sure folders exist
	FileHandler::VerifyFolderExists("res/levelData/");


	//Make sure anything loading files runs after this and anything that allocated a resource manager does so before
	FileHandler::LocateFilesInFolder(L"./res");

	m_debuggerContext.m_navigationGrid = std::make_unique<NavigationManager>(0, 0, 10, 10, 1000, 1000);
	m_debuggerContext.m_navigationGrid->initGrid();
	m_debuggerContext.m_renderGrid = std::make_unique<WorldGridRender>(m_debuggerContext.m_navigationGrid.get(), &m_applicationContext.m_textureManager);
	m_debuggerContext.m_renderGrid->initGrid();
	m_debuggerContext.m_pointManager = std::make_unique<ControlPointManager>(m_debuggerContext.m_navigationGrid.get());
	m_debuggerContext.m_pointRender = std::make_unique<ControlPointRender>(m_debuggerContext.m_pointManager.get());
	m_debuggerContext.m_squadManager = std::make_unique<SquadManager>(m_debuggerContext.m_navigationGrid.get(), m_debuggerContext.m_pointManager.get());
	m_debuggerContext.m_squadRender = std::make_unique<SquadRenderer>(m_debuggerContext.m_squadManager.get());
	m_debuggerContext.m_ImGuiManager = std::make_unique<ImGuiManager>(&m_applicationContext, &m_debuggerContext, this);

	m_debuggerContext.m_mouse = std::make_unique<Mouse>(&m_applicationContext.m_textureManager, &m_applicationContext.m_input, m_applicationContext.m_window.get());
	m_applicationContext.m_cameraManager.addCamera();
	
}
void ForwardAbstractionDebugger::onUpdate(float _dt) {
	if (Camera2D* camera = m_applicationContext.m_cameraManager.getSelectedCamera()) {
		glm::vec2 dir = { 0,0 };
		if (m_applicationContext.m_input.isKeyDown(sf::Keyboard::Key::W))
			dir.y -= _dt;
		if (m_applicationContext.m_input.isKeyDown(sf::Keyboard::Key::S))
			dir.y += _dt;
		if (m_applicationContext.m_input.isKeyDown(sf::Keyboard::Key::A))
			dir.x -= _dt;
		if (m_applicationContext.m_input.isKeyDown(sf::Keyboard::Key::D))
			dir.x += _dt;

		camera->move(dir);
		camera->addZoom(m_applicationContext.m_input.getMouseWheelDelta() * _dt);
	}
	

	if (m_applicationContext.m_input.isMouseButtonPressed(sf::Mouse::Button::Left)) {
		sf::Vector2i mousePos = m_applicationContext.m_input.getMousePos();
		glm::vec2 worldPos = { mousePos.x, mousePos.y };
		if (m_applicationContext.m_cameraManager.isCamera()) {
			worldPos = m_applicationContext.m_cameraManager.getSelectedCamera()->screenToWorld(worldPos);
		}
		switch (m_debuggerContext.m_ImGuiManager->getImGuiMode()) {
		case ImGuiModes::GRIDCONTROL:	
			m_debuggerContext.m_renderGrid->toggleWorldLocationBlocked(worldPos);
			resyncGrid(false);
			break;
		case ImGuiModes::POINTCONTROL:
			if (const uint32_t* pointID = m_debuggerContext.m_pointManager->addControlPoint(worldPos))
				m_debuggerContext.m_pointRender->addControlPoint(*pointID);
			break;
		}
		
	}

	if (m_applicationContext.m_input.isMouseButtonPressed(sf::Mouse::Button::Right)) {
		sf::Vector2i mousePos = m_applicationContext.m_input.getMousePos();
		glm::vec2 worldPos = { mousePos.x, mousePos.y };
		if (m_applicationContext.m_cameraManager.isCamera()) {
			worldPos = m_applicationContext.m_cameraManager.getSelectedCamera()->screenToWorld(worldPos);
		}
		switch (m_debuggerContext.m_ImGuiManager->getImGuiMode()) {
		case ImGuiModes::POINTCONTROL: {
				if (std::shared_ptr<ControlPointData> ptr = m_debuggerContext.m_pointManager->getClosestControlPoint(worldPos, m_debuggerContext.m_pointManager->getControlPointRadius()).lock()) {
					if (&ptr->FlowField == m_debuggerContext.selectedField) updateDebuggedField(true);
					m_debuggerContext.m_pointRender->deleteControlPoint(ptr->ID);
					m_debuggerContext.m_pointManager->deleteControlPoint(ptr->ID);
				}
			}
			break;
		}
	}

	m_debuggerContext.m_mouse->updatePosition();
}
void ForwardAbstractionDebugger::onRender(const sf::Transform& _viewMatrix) {
	
	m_debuggerContext.m_renderGrid->render(*m_applicationContext.m_window, _viewMatrix);
	m_debuggerContext.m_pointRender->render(*m_applicationContext.m_window, _viewMatrix);
	m_debuggerContext.m_squadRender->render(*m_applicationContext.m_window, _viewMatrix);

	m_debuggerContext.m_mouse->render(*m_applicationContext.m_window);
}
void ForwardAbstractionDebugger::onImGuiRender() {
	m_debuggerContext.m_ImGuiManager->ImGuiRender();
}

void ForwardAbstractionDebugger::resyncGrid(bool _regenFields) {
	updateFields(false);
	m_debuggerContext.m_renderGrid->updateGridBlocked();
	m_debuggerContext.m_pointRender->syncControlPoints();
}

void ForwardAbstractionDebugger::updateFields(bool stopDebugging) {
	m_debuggerContext.m_pointManager->updateControlPointFields();
	updateDebuggedField(stopDebugging);
}

void ForwardAbstractionDebugger::updateDebuggedField(bool stopDebugging) {
	if (stopDebugging) m_debuggerContext.selectedField = nullptr;
	if (!m_debuggerContext.selectedField) m_debuggerContext.m_renderGrid->ResetPathField();
	else  m_debuggerContext.m_renderGrid->DebugPathField(*m_debuggerContext.selectedField);
}