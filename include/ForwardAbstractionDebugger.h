#include "Application.h"
#include <SFML/Graphics/CircleShape.hpp>
#include "WorldGridRender.h"

class ForwardAbstractionDebugger : public Application {
public:
    using Application::Application;   // brings in Application(const WindowConfig&)
protected:
    virtual void onInit() override;
    virtual void onUpdate(float _dt) override;
    virtual void onRender(const sf::Transform& _viewMatrix) override;
    virtual void onImGuiRender() override;

    std::unique_ptr<WorldGridRender> grid;
};