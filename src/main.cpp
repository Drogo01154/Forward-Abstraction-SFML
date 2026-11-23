#include "SFML_Debugger/ForwardAbstractionDebugger.h"
int main() {

    WindowConfig cfg;
    cfg.title = "Forward Abstraction Debugger";

    std::unique_ptr<ForwardAbstractionDebugger> app = std::make_unique<ForwardAbstractionDebugger>(cfg);
    app->run();

    return 0;
}