#pragma once

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_transform_2d.hpp>

class Camera2D {
public:
	Camera2D() : position({ 0.f, 0.f }), rotation(0.f), zoom(1.f), viewport({ 1920, 1080 }), updated(true) {}
	Camera2D(const glm::vec2& _position, float _rotation, float _zoom, const glm::vec2& _viewport)
		: position(_position), rotation(_rotation), zoom(_zoom), viewport(_viewport), updated(true) {
	}

	inline const bool getUpdated() { return updated; }
	inline void setUpdated(bool _updated) { updated = _updated; }

	inline void setViewport(const glm::vec2& _viewport) { viewport = _viewport; updated = true; }

	inline void setPosition(const glm::vec2& _position) { position = _position; updated = true; }
	inline void setPosition(float _x, float _y) { position = { _x, _y }; updated = true; }

	inline glm::vec2 getRightVector() const { return { std::cos(rotation), std::sin(rotation) }; }
	inline glm::vec2 getUpVector()    const { return { -std::sin(rotation), std::cos(rotation) }; }

	inline void rotate(float _rotation) { rotation += _rotation;  updated = true; }
	inline void rotateDegrees(float _rotation) { rotation += glm::radians(_rotation); updated = true; }
	inline float asDegrees() { return glm::degrees(rotation); updated = true; }
	inline void setMoveSpeed(float _moveSpeed) { moveSpeed = _moveSpeed; }
	inline void setZoomSpeed(float _zoomSpeed) { zoomSpeed = _zoomSpeed; }
	inline float* getMoveSpeedPtr() { return &moveSpeed; }
	inline float* getZoomSpeedPtr() { return &zoomSpeed; }
	inline const float getMoveSpeed() { return moveSpeed; }
	inline const float getZoomSpeed() { return zoomSpeed; }
	inline float getZoom() { return zoom; }
	inline void setZoom(float _zoom) { zoom = _zoom; }
	inline void addZoom(float _delta) { zoom += _delta * zoomSpeed; }

	inline void move(const glm::vec2& _dir) { position += _dir * moveSpeed; updated = true; }
	inline void move(float _x, float _y) { position += glm::vec2(_x, _y) * moveSpeed; updated = true; }
	inline void moveUp(float _distance) {
		position += getUpVector() * _distance; updated = true;
	}
	inline void moveRight(float _distance) {
		position += getRightVector() * _distance; updated = true;
	}

	inline glm::mat3 getViewMatrix() const {
		glm::mat3 m(1.f);
		m = glm::translate(m, viewport * 0.5f);      // centre on screen
		m = glm::scale(m, glm::vec2(zoom));
		m = glm::rotate(m, -rotation);
		m = glm::translate(m, -position);
		return m;                                     // world -> screen pixels
	}
	
	inline void LookAt(glm::vec2 _target) {
		glm::vec2 d = _target - position;
		if (glm::dot(d, d) > 1e-12f) {
			rotation = std::atan2(d.y, d.x);
			updated = true;
		}
			
	}

	inline glm::vec2 worldToScreen(glm::vec2 w) const {
		return glm::vec2(getViewMatrix() * glm::vec3(w, 1.f));
	}
	inline glm::vec2 screenToWorld(glm::vec2 s) const {
		return glm::vec2(glm::inverse(getViewMatrix()) * glm::vec3(s, 1.f));
	}

protected:
	glm::vec2 position; // world position at screen centre
	float rotation; // in radians
	float zoom; // scaling stuff
	glm::vec2 viewport;

	float moveSpeed = 1000.f;
	float zoomSpeed = 1.f;

	bool updated;
};