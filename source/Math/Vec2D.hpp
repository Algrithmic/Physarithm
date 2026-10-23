#ifndef MATH_VEC2D_HPP
#define MATH_VEC2D_HPP

#include <utility>

namespace Math {
    class Vec2D {
    private:
        float m_x;
        float m_y;
    public:
        Vec2D() noexcept;                                        // Default Constructor
        Vec2D(float, float) noexcept;                 // Constructor
        Vec2D(Vec2D const &) noexcept;                  // Copy Constructor
        explicit Vec2D(std::pair<float, float>) noexcept;      // Contructor Overload
        
        ~Vec2D();                                       // Destructor

        Vec2D &operator= (Vec2D const &obj) noexcept;   // Copy Assignment
        Vec2D  operator+ (Vec2D const &obj) const noexcept;
        Vec2D &operator+=(Vec2D const &obj) noexcept;
        Vec2D  operator- (Vec2D const &obj) const noexcept;
        Vec2D  operator- ()                 const noexcept;
        Vec2D &operator-=(Vec2D const &obj) noexcept;
        Vec2D  operator/ (float const)      const;
        Vec2D &operator/=(float const);
        Vec2D  operator* (float const &obj) const noexcept;
        Vec2D &operator*=(float const &obj) noexcept;

        float magnitude(void) const noexcept;
        float dot(Vec2D const &v2) const noexcept;
        float cross(Vec2D const &v2) const noexcept;

        float x(void) const noexcept { return m_x; }
        float y(void) const noexcept { return m_y; }
    };

    Vec2D operator*(float scalar, Vec2D const &obj) noexcept;
}

#endif