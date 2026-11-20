#pragma once

#include <imgui.h>
#include <vector>
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>
#include "Utility.h"
#include <string_view>
#include <cstring>
#include "ResourceManager.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;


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

	template<typename Resource>
	inline Instance<std::string, Resource> ResourceSelectFunction(const char* ImGuiTag, ResourceManager<Resource>& resourceManager) {
		static int selectedValue = -1;
		const std::vector<const char*>& charVec = resourceManager.getCharVec();
		if (ImGui::Combo(ImGuiTag, &selectedValue, charVec.data(), charVec.size())) {
			return resourceManager.getResource(std::string(charVec[selectedValue]));
		}
		return Instance<std::string, Resource>();
	}

	template<typename Type>
	inline const char* FileSelectFunction(const char* ImGuiTag) {
		static int selectedValue = -1;

		std::shared_ptr<std::vector<const char*>> charVec = FileHandler::getCharVec<json>();
		if (ImGui::Combo(ImGuiTag, &selectedValue, charVec->data(), charVec->size())) {}
		return (selectedValue >= 0) ? (*charVec)[selectedValue] : nullptr;
	}

	struct Buffer256 { char data[256] = {}; };

	inline Buffer256& InputName(const std::string& ImGuiTag) {

		static std::unordered_map<std::string, Buffer256> bufferMap;

		Buffer256& buf = bufferMap.try_emplace(ImGuiTag).first->second;

		ImGui::InputText(ImGuiTag.c_str(), buf.data, sizeof(buf.data));
			
		return buf;
	}
}
