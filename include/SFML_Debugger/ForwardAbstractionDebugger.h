#include "SFML_Framework/Application.h"
#include <SFML/Graphics/CircleShape.hpp>
#include "Mouse.h"
#include "Core/SerialisationManager.h"
#include "Forward_Abstraction/WorldGridData.h"
#include <memory>

enum Directions : uint8_t;

class NavigationManager;
class WorldGridRender;
class ControlPointManager;
class ControlPointRender;
class SquadManager;
class SquadRenderer;
class ImGuiManager;

struct ForwardAbstractionContext {

    ForwardAbstractionContext();
    ~ForwardAbstractionContext();

    std::unique_ptr<NavigationManager> m_navigationGrid;
    std::unique_ptr<WorldGridRender> m_renderGrid;
    std::unique_ptr<ControlPointManager> m_pointManager;
    std::unique_ptr<ControlPointRender> m_pointRender;
    std::unique_ptr<SquadManager> m_squadManager;
    std::unique_ptr<SquadRenderer> m_squadRender;
    std::unique_ptr<ImGuiManager> m_ImGuiManager;

    std::unique_ptr<Mouse> m_mouse;
    SerialisationManager m_jsonManager;

    WorldGridData<Directions>* selectedField = nullptr;

    int selectedTeam = -1;
    int selectedSquad = -1;
};


class ForwardAbstractionDebugger : public Application {
public:
    using Application::Application;   // brings in Application(const WindowConfig&)

    void updateFields(bool _stopDebugging);
    void updateDebuggedField(bool _stopDebugging);
    void resyncGrid(bool _regenFields);
protected:
    virtual void onInit() override;
    virtual void onUpdate(float _dt) override;
    virtual void onRender(const sf::Transform& _viewMatrix) override;
    virtual void onImGuiRender() override;

    ForwardAbstractionContext m_debuggerContext;
};