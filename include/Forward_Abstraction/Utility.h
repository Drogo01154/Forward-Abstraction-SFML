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