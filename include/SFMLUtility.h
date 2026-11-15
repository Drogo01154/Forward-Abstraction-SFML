#pragma once
#include <SFML/Graphics.hpp>
#include <glm/glm.hpp>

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

	inline sf::Transform toSf(const glm::mat3& m) {
		return sf::Transform(m[0][0], m[1][0], m[2][0],
			m[0][1], m[1][1], m[2][1],
			m[0][2], m[1][2], m[2][2]);
	}
}