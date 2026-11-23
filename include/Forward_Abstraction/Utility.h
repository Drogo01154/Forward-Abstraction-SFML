#pragma once

#include <glm/glm.hpp>
#include <string>
#include <charconv>
#include <optional>
#include <string_view>
#include <cctype>
#include <algorithm>


namespace utils {

	inline std::optional<uint32_t> toSize(std::string_view _s) {
		uint32_t value{};
		auto [ptr, ec] = std::from_chars(_s.data(), _s.data() + _s.size(), value);
		if (ec != std::errc{} || ptr != _s.data() + _s.size())
			return std::nullopt;
		return value;
	}

	inline void toLower(std::string& _s) {
		std::transform(_s.begin(), _s.end(), _s.begin(),
			[](unsigned char _c) { return static_cast<char>(std::tolower(_c)); });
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