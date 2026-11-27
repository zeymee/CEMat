#pragma once
#include "MathTypes.hpp"
#include "MathExt.hpp"
#include "utils.hpp"

#include <iomanip>
namespace sg
{
template<class T>
class Matrix3x3T
{
    friend class Matrix3x3;
    friend class Mtrx3x3Ops;
    friend class Motion;

    struct ConstKey{};

    const T& t_;

public:
    explicit Matrix3x3T(ConstKey, const T& m) : t_(m) {}
    Matrix3x3T() = delete;

    T operator*(const T& other);
    T operator*(const Matrix3x3T<T>& other);
};

class Matrix3x3
{
    friend class Matrix3x3T<Matrix3x3>;
    friend class Mtrx3x3Ops;
    friend class Motion;

    sg::cVector4 m_[3]{ };
    sg::cVector4 padding;
public:
    consteval Matrix3x3() = default;
    consteval Matrix3x3(sg::cFloat3 row0, sg::cFloat3 row1, sg::cFloat3 row2)
    {
        m_[0] = sg::cVector4({ row0.x, row0.y, row0.z, 0.f });
        m_[1] = sg::cVector4({ row1.x, row1.y, row1.z, 0.f });
        m_[2] = sg::cVector4({ row2.x, row2.y, row2.z, 0.f });
    }
    consteval Matrix3x3(sg::cFloat3 diag)
    {
        m_[0] = sg::cVector4({ diag.x, 0.f, 0.f, 0.f });
        m_[1] = sg::cVector4({ 0.f, diag.y, 0.f, 0.f });
        m_[2] = sg::cVector4({ 0.f, 0.f, diag.z, 0.f });
    }

    Matrix3x3(sg::Float3 row0, sg::Float3 row1, sg::Float3 row2)
    {
        m_[0].data = _mm_set_ps(0.f, row0.z, row0.y, row0.x);
        m_[1].data = _mm_set_ps(0.f, row1.z, row1.y, row1.x);
        m_[2].data = _mm_set_ps(0.f, row2.z, row2.y, row2.x);
    }
    Matrix3x3(sg::Float3 diag)  
    {
        m_[0].data = _mm_set_ps(0.f, 0.f, 0.f, diag.x);
        m_[1].data = _mm_set_ps(0.f, 0.f, diag.y, 0.f);
        m_[2].data = _mm_set_ps(0.f, diag.z, 0.f, 0.f);
    }

    Matrix3x3(const Matrix3x3& other) = default;

    Matrix3x3(Matrix3x3T<Matrix3x3>& other)
    {
        __m128 zero = _mm_set_ps1(0.f);
        unroll_for<3>([&](size_t i)
        { m_[i] = other.t_.m_[i]; });
        _MM_TRANSPOSE4_PS(m_[0].data, m_[1].data, m_[2].data, zero);
    }

    Matrix3x3 operator*(const Matrix3x3& other) const;
    Matrix3x3 operator*(const Matrix3x3T<Matrix3x3>& other) const;

    void print() const
    {
        std::cout << m_[0].x << " " << m_[0].y << " " << m_[0].z << std::endl;
        std::cout << m_[1].x << " " << m_[1].y << " " << m_[1].z << std::endl;
        std::cout << m_[2].x << " " << m_[2].y << " " << m_[2].z << std::endl;
    }
    Matrix3x3 invert() const;
	auto T() const
	{ return Matrix3x3T<Matrix3x3>(Matrix3x3T<Matrix3x3>::ConstKey{}, *this); }
};
}