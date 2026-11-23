
#include <cmath>
#include <numbers>

namespace MHelp {
	inline float rotationFromDirection(glm::vec2 dir)
	{
		return std::atan2(dir.y, dir.x);   // range (-π, π]
	}

	inline bool decompose(const glm::mat3& _m, glm::vec2& _translation, float& _rotation, glm::vec2& _scale, float& _skew) {

		_translation = glm::vec2(0.f);
		_rotation = 0.f;
		_scale = glm::vec2(1.f);
		_skew = 0.f;

		const float eps = 1e-6f;
		if (std::abs(_m[0][2]) > eps || std::abs(_m[1][2]) > eps ||
			std::abs(_m[2][2] - 1.f) > eps)
			return false;


		_translation = glm::vec2(_m[2]);

		const glm::vec2 a(_m[0]);
		const glm::vec2 b(_m[1]);

		const float sx = glm::length(a);
		if (sx < eps) return false;

		const glm::vec2 r = a / sx;
		const glm::vec2 perp(-r.y, r.x);
		const float sy = glm::dot(b, perp);

		_scale = glm::vec2(sx, sy);
		_rotation = std::atan2(r.y, r.x);
		_skew = (std::abs(sy) > eps) ? glm::dot(b, r) / sy : 0.f;
		return true;
	}

	//Helper function for wrapping degrees -180, 180
	template<typename T>
	inline float WrapDegrees(T deg) {
		deg = fmodf(deg + 180.f, 360.f);
		if (deg < 0.f) deg += 360.f;
		return deg - 180.f;
	}

	template<typename T>
	//Helper function for wrapping radians -PI, PI
	inline float WrapRadians(T rad) {
		T PI2 = std::numbers::pi * 2.f;
		rad = fmodf(rad + std::numbers::pi, PI2);
		if (rad < 0.f) rad += PI2;
		return rad - std::numbers::pi;
	}

	template <typename T, glm::length_t N, glm::qualifier P>
	inline glm::vec<N, T, P> WrapRadians(glm::vec<N, T, P> vec) {
		for (glm::length_t i = 0; i < N; ++i)
		{
			vec[i] = WrapRadians(vec[i]);
		}
	}

	template <typename T, glm::length_t N, glm::qualifier P>
	inline glm::vec<N, T, P> WrapDegrees(glm::vec<N, T, P> vec) {
		for (glm::length_t i = 0; i < N; ++i)
		{
			vec[i] = WrapDegrees(vec[i]);
		}
	}

  
}