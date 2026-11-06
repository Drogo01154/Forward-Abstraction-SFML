#include <glm/glm.hpp>
#include <SFML/Graphics.hpp>

namespace utils {

	template <typename T, glm::qualifier Q = glm::defaultp>
	glm::vec<2, T, Q> toGLM(const sf::Vector2<T>& _vec) {
		return glm::vec<2, T, Q>(_vec.x, _vec.y);
	}

	template <typename T, glm::qualifier Q = glm::defaultp>
	glm::vec<3, T, Q> toGLM(const sf::Vector3<T>& _vec) {
		return glm::vec<3, T, Q>(_vec.x, _vec.y);
	}

	template <typename T, glm::qualifier Q>
	sf::Vector2<T> toSFML(const glm::vec<2, T, Q>& _vec) {
		return sf::Vector2<T>(_vec.x, _vec.y);
	}

	template <typename T, glm::qualifier Q>
	sf::Vector3<T> toSFML(const glm::vec<3, T, Q>& _vec) {
		return sf::Vector3<T>(_vec.x, _vec.y);
	}
}