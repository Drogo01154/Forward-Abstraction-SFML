

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_transform_2d.hpp>
#include <Forward_Abstraction/Utility.h>
#include <Forward_Abstraction/MathHelpers.h>

struct Transform2D {
	glm::vec2 position{ 0.f };
	float rotation = 0.f;
	glm::vec2 scale{ 1.f };
	glm::vec2 origin{ 0.f };	//Pivot in local space

    glm::mat3 asMatrix() const {
        glm::mat3 m(1.f);
        m = glm::translate(m, position);
        m = glm::rotate(m, rotation);
        m = glm::scale(m, scale);
        m = glm::translate(m, -origin);
        return m;
    }

    static bool fromMatrix(const glm::mat3& _m, Transform2D& _out) {
        Transform2D t;

        float skew;
        if (!MHelp::decompose(_m, t.position, t.rotation, t.scale, skew))
            return false;
        _out = t;
        return true;
    }

    Transform2D operator*(const Transform2D& _A) const {
        Transform2D t;
        fromMatrix(asMatrix() * _A.asMatrix(), t);
        return t;
    }

    void rotate(float _rotation) { rotation += _rotation; }
    void rotateDegrees(float _rotation) { rotation += glm::radians(_rotation); }
    float asDegrees() { return glm::degrees(rotation); }

    glm::vec2 getRightVector() const { return { std::cos(rotation), std::sin(rotation) }; }
    glm::vec2 getUpVector()    const { return { -std::sin(rotation), std::cos(rotation) }; }

    void move(const glm::vec2& _vec) { position += _vec; }
    void move(float _x, float _y) { position += glm::vec2(_x, _y); }
    void move(float _distance) {
        position += getUpVector() * _distance; 
    }

    void LookAt(glm::vec2 _target) {
        glm::vec2 d = _target - position;
        if (glm::dot(d, d) > 1e-12f)
            rotation = std::atan2(d.y, d.x);
    }

};
