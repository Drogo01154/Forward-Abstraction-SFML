#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_transform_2d.hpp>

class camera2D {
public:
	camera2D(const glm::vec2& _position = { 0, 0 }, float _rotation = 0.f, float _zoom = 1.f, const glm::vec2& _viewport = { 1920.f, 1080.f }) 
		: position(_position), rotation(_rotation), zoom(_zoom), viewport(_viewport) {}

	const bool getUpdated() { return updated; }
	void setUpdated(bool _updated) { updated = _updated; }
	
	void setPosition(const glm::vec2& _position) { position = _position; updated = true; }
	void setPosition(float _x, float _y) { position = { _x, _y }; updated = true; }

	glm::vec2 getRightVector() const { return { std::cos(rotation), std::sin(rotation) }; }
	glm::vec2 getUpVector()    const { return { -std::sin(rotation), std::cos(rotation) }; }

	void rotate(float _rotation) { rotation += _rotation;  updated = true; }
	void rotateDegrees(float _rotation) { rotation += glm::radians(_rotation); updated = true; }
	float asDegrees() { return glm::degrees(rotation); updated = true; }

	void move(const glm::vec2& _vec) { position += _vec; updated = true; }
	void move(float _x, float _y) { position += glm::vec2(_x, _y); updated = true; }
	void move(float _distance) { 
		position += getUpVector() * _distance; updated = true;
	}
	void moveRight(float _distance) {
		position += getRightVector() * _distance; updated = true;
	}

	glm::mat3 viewMatrix() const {
		glm::mat3 m(1.f);
		m = glm::translate(m, viewport * 0.5f);      // centre on screen
		m = glm::scale(m, glm::vec2(zoom));
		m = glm::rotate(m, -rotation);
		m = glm::translate(m, -position);
		return m;                                     // world -> screen pixels
	}
	
	void LookAt(glm::vec2 _target) {
		glm::vec2 d = _target - position;
		if (glm::dot(d, d) > 1e-12f) {
			rotation = std::atan2(d.y, d.x);
			updated = true;
		}
			
	}

	glm::vec2 worldToScreen(glm::vec2 w) const {
		return glm::vec2(viewMatrix() * glm::vec3(w, 1.f));
	}
	glm::vec2 screenToWorld(glm::vec2 s) const {
		return glm::vec2(glm::inverse(viewMatrix()) * glm::vec3(s, 1.f));
	}

protected:
	glm::vec2 position; // world position at screen centre
	float rotation; // in radians
	float zoom; // scaling stuff
	glm::vec2 viewport;

	bool updated = false;
};