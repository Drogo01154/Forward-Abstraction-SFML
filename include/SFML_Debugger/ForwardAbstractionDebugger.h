#include "SFML_Framework/Application.h"
#include <SFML/Graphics/CircleShape.hpp>
#include "Forward_Abstraction/ControlPointManager.h"
#include "WorldGridRender.h"
#include "Mouse.h"
#include "Core/SerialisationManager.h"
#include "Forward_Abstraction/SquadManager.h"
#include "SFML_Debugger/SquadRenderer.h"
#include "ControlPointRender.h"
#include "SquadShape.h"
enum class ImGuiModes {
    FILEHANDLING,
    GRIDCONTROL,
    POINTCONTROL,
	SQUADCONTROL
};

class ForwardAbstractionDebugger : public Application {
public:
    using Application::Application;   // brings in Application(const WindowConfig&)
protected:
    virtual void onInit() override;
    virtual void onUpdate(float _dt) override;
    virtual void onRender(const sf::Transform& _viewMatrix) override;
    virtual void onImGuiRender() override;

    std::unique_ptr<NavigationManager> m_navigationGrid;
    std::unique_ptr<WorldGridRender> m_renderGrid;
    std::unique_ptr<ControlPointManager> m_pointManager;
    std::unique_ptr<ControlPointRender> m_pointRender;
	std::unique_ptr<SquadManager> m_squadManager;
    std::unique_ptr<SquadRenderer> m_squadRender;

    std::unique_ptr<Mouse> m_mouse;
    SerialisationManager m_jsonManager;

    WorldGridData<Directions>* selectedField = nullptr;

    ImGuiModes ImGuiMode;

    int selectedTeam = -1;
    int selectedSquad = -1;

    void UpdateFields(bool _stopDebugging);
    void UpdateDebuggedField(bool _stopDebugging);
    void DebugFieldButton(const char* _tag, WorldGridData<Directions>* _field);
    void resyncGrid(bool _regenFields);
};