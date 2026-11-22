#include "Application.h"
#include <SFML/Graphics/CircleShape.hpp>
#include "ControlPointManager.h"
#include "WorldGridRender.h"
#include "Mouse.h"
#include "SerialisationManager.h"
#include "ControlPointManager.h"
#include "ControlPointRender.h"

enum class ImGuiModes {
    FILEHANDLING,
    GRIDCONTROL,
    POINTCONTROL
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

    std::unique_ptr<Mouse> m_mouse;
    SerialisationManager m_jsonManager;

    WorldGridData<glm::vec2>* selectedField = nullptr;

    ImGuiModes ImGuiMode;

    void UpdateFields(bool _stopDebugging);
    void UpdateDebuggedField(bool _stopDebugging);
    void DebugFieldButton(const char* _tag, WorldGridData<glm::vec2>* _field);
    void resyncGrid(bool _regenFields);
};