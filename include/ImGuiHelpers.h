#include <imgui.h>
#include <vector>
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>
#include <numbers>

namespace ImGuiHelp {
	inline bool ImGuiVec3Slider(const char* label, glm::vec3& vec,
		float v_min, float v_max,
		const char* format = "%.3f",
		ImGuiSliderFlags flags = 0)
	{
		return ImGui::SliderFloat3(label, &vec.x, v_min, v_max, format, flags);
	}

	//Helper function for ImGui drag slider with XMFLOAT3
	inline bool ImGuiDragVec3(const char* label, glm::vec3& vec,
		float v_speed = 1.0f, float v_min = 0.0f,
		float v_max = 0.0f, const char* format = "%.3f",
		ImGuiSliderFlags flags = 0)
	{
		return ImGui::DragFloat3(label, &vec.x, v_speed, v_min, v_max, format, flags);
	}

	//Helper function for wrapping degrees -180, 180
	inline float WrapDegrees(float deg) {
		deg = fmodf(deg + 180.f, 360.f);
		if (deg < 0.f) deg += 360.f;
		return deg - 180.f;
	}

	//Helper function for wrapping radians -PI, PI
	inline float WrapRadians(float rad) {
		float PI2 = std::numbers::pi * 2;
		rad = fmodf(rad + std::numbers::pi, PI2);
		if (rad < 0.f) rad += PI2;
		return rad - std::numbers::pi;
	}
}
