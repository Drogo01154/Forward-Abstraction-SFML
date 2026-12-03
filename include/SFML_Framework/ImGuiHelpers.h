#pragma once

#include <imgui.h>
#include <vector>
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>
#include "Forward_Abstraction/Utility.h"
#include <string_view>
#include <cstring>
#include "Core/ResourceManager.h"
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

	inline int ComboSelectIndex(const char* tag, const std::vector<const char*>& items) {
		static std::map<std::string, int> selections;

		auto [it, inserted] = selections.try_emplace(tag, -1);
		int& value = it->second;

		const int count = static_cast<int>(items.size());
		if (value >= count) value = count - 1;

		ImGui::Combo(tag, &value, items.data(), count);

		return value;
	}

	inline const char* ComboSelect(const char* tag, const std::vector<const char*>& items) {
		const int idx = ComboSelectIndex(tag, items);
		return idx >= 0 ? items[idx] : nullptr;
	}

	inline const char* SelectFunction(const char* tag, const std::vector<const char*>& items) {
		return ComboSelect(tag, items);
	}

	template<typename Type>
	inline const char* FileSelectFunction(const char* tag) {
		auto charVec = FileHandler::getCharVec<Type>();
		return ComboSelect(tag, *charVec);
	}

	template<typename Resource>
	inline Instance<std::string, Resource> ResourceSelectFunction(const char* tag, ResourceManager<Resource>& resourceManager) {
		const char* result = ComboSelect(tag, resourceManager.getCharVec());
		return result
			? resourceManager.getResource(std::string(result))
			: Instance<std::string, Resource>();
	}

	struct Buffer256 { char data[256] = {}; };

	inline Buffer256& InputName(const std::string& ImGuiTag) {

		static std::unordered_map<std::string, Buffer256> bufferMap;

		Buffer256& buf = bufferMap.try_emplace(ImGuiTag).first->second;

		ImGui::InputText(ImGuiTag.c_str(), buf.data, sizeof(buf.data));
			
		return buf;
	}
	
	inline bool SliderUnsignedN(const char* label, glm::uint* v, int components, glm::uint v_min, glm::uint v_max, const char* format = "%u", ImGuiSliderFlags flags = 0) {
		return ImGui::SliderScalarN(label, ImGuiDataType_U32, v, components, &v_min, &v_max, format, flags);
	}
	
	class FilteredCombo {
	public:
		FilteredCombo(const std::string& _tag, const std::vector<std::string>& _strings) : tag(_tag) {
			updateItems(_strings);
		}

		inline void updateItems(const std::vector<std::string>& _strings) {
			strings.clear();
			filtered.clear();
			map.clear();
			filtered.reserve(_strings.size());
			strings.reserve(_strings.size());
			map.reserve(_strings.size());
			int index = 0;
			for (auto& string : _strings) {
				strings.push_back(string.c_str());
				filtered.push_back(string.c_str());
				map.push_back(index);
				++index;
			}
			filteredValue = -1;
		}

		inline int getSelectedIndex() const {
			return filteredValue >= 0 && filteredValue < map.size() ? map[filteredValue] : -1;
		}

		inline int ComboSelectIndex() {
			ImGui::Combo(tag.c_str(), &filteredValue, filtered.data(), static_cast<int>(filtered.size()));
			return getSelectedIndex();
		}

		inline const char* ComboSelect() {
			const int idx = ComboSelectIndex();
			return idx >= 0 ? strings[idx] : nullptr;
		}

		inline const char* SelectFunction() {
			return ComboSelect();
		}

		inline bool  FilterIndex(int index) {
			for (int i = 0; i < static_cast<int>(filtered.size()); ++i) {
				if (map[i] != index) continue;

				filtered.erase(filtered.begin() + i);
				map.erase(map.begin() + i);

				if (i < filteredValue)       --filteredValue;     
				else if (i == filteredValue) filteredValue = -1;   
				return true;
			}
			return false;
		}
	protected:
		std::string tag;
		std::vector<const char*> strings;
		std::vector<const char*> filtered;
		std::vector<int> map;                       // filtered index -> original index
		int filteredValue = -1;
	};
}
