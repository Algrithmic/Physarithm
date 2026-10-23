#include <stdexcept>
#include <cmath>

#include "Math/Vec2D.hpp"

namespace Math {
    Vec2D::Vec2D() noexcept :
        m_x(0.0f),
        m_y(0.0f)
    {
        // Default Constructor
    }

    Vec2D::Vec2D(float x, float y) noexcept : 
        m_x(x), 
        m_y(y) 
    {
        // Constructor
    }

    Vec2D::Vec2D(Vec2D const &obj) noexcept : 
        m_x(obj.m_x), 
        m_y(obj.m_y)
    {
        // Copy Constructor
    }

    Vec2D::Vec2D(std::pair<float, float> pair) noexcept :
        m_x(pair.first), 
        m_y(pair.second)
    {
        // Constructor Overload
    }

    Vec2D &Vec2D::operator=(Vec2D const &obj) noexcept { // Copy Assignment 
        if (this != &obj) {
            m_x = obj.m_x;
            m_y = obj.m_y;
        }
        return *this;
    }

    Vec2D Vec2D::operator+(Vec2D const &obj) const noexcept{
        return Vec2D(m_x + obj.m_x, m_y + obj.m_y);
    }

    Vec2D &Vec2D::operator+=(Vec2D const &obj) noexcept {
        m_x = m_x + obj.m_x;
        m_y = m_y + obj.m_y;
        return *this;
    }

    Vec2D Vec2D::operator-(Vec2D const &obj) const noexcept {
        return Vec2D(m_x - obj.m_x, m_y - obj.m_y);
    }

    Vec2D Vec2D::operator-() const noexcept {
        return Vec2D(-m_x, -m_y);
    }

    Vec2D &Vec2D::operator-=(Vec2D const &obj) noexcept {
        m_x = m_x - obj.m_x;
        m_y = m_y - obj.m_y;
        return *this;
    }

    Vec2D Vec2D::operator/(float const scalar) const {
        if (scalar == 0.0f) {
            throw std::domain_error("Divide by zero error");
        }
        return Vec2D(m_x / scalar, m_y / scalar); 
    }

    Vec2D &Vec2D::operator/=(float const scalar) {
        if (scalar == 0.0f) {
            throw std::domain_error("Divide by zero error");
        }
        m_x = m_x / scalar;
        m_y = m_y / scalar;
        return *this;
    }

    Vec2D Vec2D::operator*(float const &scalar) const noexcept {
        return Vec2D(scalar * m_x, scalar * m_y);
    }

    Vec2D &Vec2D::operator*=(float const &scalar) noexcept {
        m_x = scalar * m_x;
        m_y = scalar * m_y;
        return *this;
    }

    float Vec2D::magnitude(void) const noexcept {
        return std::hypot(m_x, m_y);
    }

    float Vec2D::dot(Vec2D const &v2) const noexcept {
        return m_x*v2.m_x + m_y*v2.m_x;
    }

    float Vec2D::cross(Vec2D const &v2) const noexcept {
        return m_x*v2.m_y - m_y*v2.m_x;
    }

    Vec2D operator*(float scalar, Vec2D const &v) noexcept {
        return Vec2D(scalar * v.x(), scalar * v.y());
    }
}