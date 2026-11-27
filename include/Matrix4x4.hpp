#pragma once
#include  "MathTypes.hpp"
#include "MathExt.hpp"
#include "utils.hpp"

#include <iomanip>
namespace sg
{
template<class T>
class Matrix4x4T
{
	friend class Matrix4x4;
	friend class MtrxOps;
	friend class Motion;

	struct ConstKey {};

	const T& t_;
public:
	explicit Matrix4x4T(ConstKey, const T& m) : t_(m) {}
	Matrix4x4T() = delete;

	T operator*(const T& other);
	T operator*(const Matrix4x4T<T>& other);


};

class Matrix4x4
{
	friend class Motion;
	friend class Matrix4x4T<Matrix4x4>;
	friend class MtrxOps;

	sg::cVector4 m_[4]{ };
public:
	consteval Matrix4x4() = default;

	consteval Matrix4x4(sg::cFloat4 row0, sg::cFloat4 row1, sg::cFloat4 row2, sg::cFloat4 row3)
	{
		m_[0] = sg::cVector4({row0.x, row0.y, row0.z, row0.w});
		m_[1] = sg::cVector4({ row1.x, row1.y, row1.z, row1.w });
		m_[2] = sg::cVector4({ row2.x, row2.y, row2.z, row2.w });
		m_[3] = sg::cVector4({ row3.x, row3.y, row3.z, row3.w });
	}
	consteval Matrix4x4(sg::cFloat4 diag)
	{
		m_[0] = sg::cVector4(sg::cFloat4(diag.x, 0.f, 0.f, 0.f));
		m_[1] = sg::cVector4(sg::cFloat4(0.f, diag.y, 0.f, 0.f));
		m_[2] = sg::cVector4(sg::cFloat4(0.f, 0.f, diag.z , 0.f));
		m_[3] = sg::cVector4(sg::cFloat4(0.f, 0.f, 0.f, diag.w));
	}

	Matrix4x4(sg::Float4 row0, sg::Float4 row1, sg::Float4 row2, sg::Float4 row3)
	{
		m_[0].data = _mm_set_ps(row0.w, row0.z, row0.y, row0.x);
		m_[1].data = _mm_set_ps(row1.w, row1.z, row1.y, row1.x);
		m_[2].data = _mm_set_ps(row2.w, row2.z, row2.y, row2.x);
		m_[3].data = _mm_set_ps(row3.w, row3.z, row3.y, row3.x);
	}

	Matrix4x4(sg::Float4 diag)
	{
		m_[0].data = _mm_set_ps(0.f, 0.f, 0.f, diag.x);
		m_[1].data = _mm_set_ps(0.f, 0.f, diag.y, 0.f);
		m_[2].data = _mm_set_ps(0.f, diag.z, 0.f, 0.f);
		m_[3].data = _mm_set_ps(diag.w, 0.f, 0.f, 0.f);
	}

	Matrix4x4(const Matrix4x4& other) = default;

	Matrix4x4& operator=(const Matrix4x4& other) = default;
	Matrix4x4& operator=(Matrix4x4T<Matrix4x4>& other)
	{
		unroll_for<4>([&](size_t i)
			{ m_[i] = other.t_.m_[i]; });
		_MM_TRANSPOSE4_PS(m_[0].data, m_[1].data, m_[2].data, m_[3].data);
		return *this;
	}
	Matrix4x4(Matrix4x4T<Matrix4x4>& other)
	{
		unroll_for<4>([&](size_t i)
			{ m_[i] = other.t_.m_[i]; });
		_MM_TRANSPOSE4_PS(m_[0].data, m_[1].data, m_[2].data, m_[3].data);
	}

	auto T() const
	{ return Matrix4x4T<Matrix4x4>(Matrix4x4T<Matrix4x4>::ConstKey{}, *this); }

	void print() const
	{
		std::cout << "Matrix4x4: " << std::fixed << std::setprecision(3) <<
			"\nRow 0: " << m_[0].x << ", " << m_[0].y << ", " << m_[0].z << ", " << m_[0].w <<
			"\nRow 1: " << m_[1].x << ", " << m_[1].y << ", " << m_[1].z << ", " << m_[1].w <<
			"\nRow 2: " << m_[2].x << ", " << m_[2].y << ", " << m_[2].z << ", " << m_[2].w <<
			"\nRow 3: " << m_[3].x << ", " << m_[3].y << ", " << m_[3].z << ", " << m_[3].w <<
		std::endl;
	}

	void cpy(void* dest) const
	{
		unroll_for<4>([&](size_t i)
		{
			float* fdest = static_cast<float*>(dest);
			fdest[i * 4 + 0] = m_[i].x;
			fdest[i * 4 + 1] = m_[i].y;
			fdest[i * 4 + 2] = m_[i].z;
			fdest[i * 4 + 3] = m_[i].w;
		});
	}

	Matrix4x4 operator*(const Matrix4x4& other);
	Matrix4x4 operator*(const Matrix4x4T<Matrix4x4>& other);

	void operator*=(const Matrix4x4 & other);
	void operator*=(const Matrix4x4T<Matrix4x4>& other);
};
}
