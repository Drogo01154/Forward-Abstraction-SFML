
#include <cstdint> 

enum class ImGuiModes {
	FILEHANDLING,
	GRIDCONTROL,
	POINTCONTROL,
	SQUADCONTROL
};

enum Directions : uint8_t;

struct ForwardAbstractionContext;

struct ApplicationContext;

class ForwardAbstractionDebugger;

template<typename T>
class WorldGridData;

class ImGuiManager {
public:
	ImGuiManager(ApplicationContext* _applicationContext, ForwardAbstractionContext* _debuggerContext, ForwardAbstractionDebugger* _application);

	ImGuiModes getImGuiMode() { return mode; }

	void onUpdate(float _dt);

	void ImGuiRender();

	void FileHandleRender();

	void GridControlRender();

	void PointControlRender();

	void SquadControlRender();

	void debugFieldButton(const char* _tag, WorldGridData<Directions>* _field);

protected:
	ApplicationContext* m_applicationContext;
	ForwardAbstractionContext* m_debuggerContext;
	ForwardAbstractionDebugger* m_application;

	ImGuiModes mode;
};