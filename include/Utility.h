#pragma once

#include <glm/glm.hpp>
#include <SFML/Graphics.hpp>
#include <string>
#include <charconv>
#include <optional>
#include <string_view>
#include <cctype>
#include <algorithm>

namespace utils {

	template <typename T, glm::qualifier Q = glm::defaultp>
	inline glm::vec<2, T, Q> toGLM(const sf::Vector2<T>& _vec) {
		return glm::vec<2, T, Q>(_vec.x, _vec.y);
	}

	template <typename T, glm::qualifier Q = glm::defaultp>
	inline glm::vec<3, T, Q> toGLM(const sf::Vector3<T>& _vec) {
		return glm::vec<3, T, Q>(_vec.x, _vec.y, _vec.z);
	}

	template <typename T, glm::qualifier Q>
	inline sf::Vector2<T> toSFML(const glm::vec<2, T, Q>& _vec) {
		return sf::Vector2<T>(_vec.x, _vec.y);
	}

	template <typename T, glm::qualifier Q>
	inline sf::Vector3<T> toSFML(const glm::vec<3, T, Q>& _vec) {
		return sf::Vector3<T>(_vec.x, _vec.y);
	}

	inline std::optional<uint32_t> toSize(std::string_view s) {
		uint32_t value{};
		auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
		if (ec != std::errc{} || ptr != s.data() + s.size())
			return std::nullopt;
		return value;
	}

	inline void toLower(std::string& s) {
		std::transform(s.begin(), s.end(), s.begin(),
			[](unsigned char c) { return static_cast<char>(std::tolower(c)); });
	}
}

namespace FA {
	struct SquadId {
		SquadId() = default;
		SquadId(uint32_t _team, uint32_t _squad) : team(_team), squad(_squad) {}
		uint32_t team = 0;
		uint32_t squad = 0;
	};

	//overload == operator
	inline bool operator==(const SquadId& l, const SquadId& r) {
		return l.team == r.team && l.squad == r.squad;
	}

	//overide not equal to 
	inline bool operator!=(const SquadId& l, const SquadId& r) { return !(l == r); }

	struct SkirmishData {
		SkirmishData() = default;
		SkirmishData(const SquadId& _a, const SquadId& _b) : a(_a), b(_b) {}
		SquadId a;
		SquadId b;
	};

	inline bool operator==(const SkirmishData& l, const SkirmishData& r) {
		return l.a == r.a && l.b == r.b;
	}

	inline std::string squadToKey(const SquadId& _id) {
		return std::to_string(_id.team) + "_" + std::to_string(_id.squad);
	}

	inline SquadId squadFromKey(std::string_view _key) {
		size_t i = _key.find('_');
		if (i == std::string_view::npos) return SquadId();
		auto teamOpt = utils::toSize(_key.substr(0, i));
		auto squadOpt = utils::toSize(_key.substr(i + 1));
		if (!teamOpt || !squadOpt) {
			return SquadId();
		}
		return SquadId(*teamOpt, *squadOpt);
	}

	inline std::string skirmishToKey(const SkirmishData& _sData) {
		return squadToKey(_sData.a) + "-" + squadToKey(_sData.b);
	}

	inline SkirmishData skirmishFromKey(const std::string& _key) {
		size_t i = _key.find('-');
		if (i == std::string::npos) return SkirmishData();

		return SkirmishData(
			squadFromKey(std::string_view(_key).substr(0, i)),
			squadFromKey(std::string_view(_key).substr(i + 1))
		);
	}


}