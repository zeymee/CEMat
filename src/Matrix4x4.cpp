#pragma once
#include "Matrix4x4.hpp"

namespace sg
{
struct MtrxOps
{
	template<sg::MatrixLayout l1, sg::MatrixLayout l2>
	static __FORCEINLINE Matrix4x4 multiply(const Matrix4x4& m1, const Matrix4x4& m2);
};

template<>
static __FORCEINLINE Matrix4x4 MtrxOps::multiply<sg::MatrixLayout::eRowMajor, sg::MatrixLayout::eRowMajor>(const Matrix4x4& m1, const Matrix4x4& m2)
{
	Matrix4x4 result;

	__m128 row0 = m2.m_[0].data;
	__m128 row1 = m2.m_[1].data;
	__m128 row2 = m2.m_[2].data;
	__m128 row3 = m2.m_[3].data;

	unroll_for<4>([&](size_t i)
		{
			__m128 col = m1.m_[i].data;

			__m128 accum = _mm_mul_ps(
				_mm_permute_ps(col, _MM_SHUFFLE(0, 0, 0, 0)),
				row0
			);
			__m128 accum1 = _mm_mul_ps(
				_mm_permute_ps(col, _MM_SHUFFLE(3, 3, 3, 3)),
				row3
			);

			accum = _mm_fmadd_ps(
				_mm_permute_ps(col, _MM_SHUFFLE(1, 1, 1, 1)),
				row1,
				accum
			);
			accum1 = _mm_fmadd_ps(
				_mm_permute_ps(col, _MM_SHUFFLE(2, 2, 2, 2)),
				row2,
				accum1
			);
			
			result.m_[i].data = _mm_add_ps(accum, accum1);
		});
	return result;
}

template<>
static __FORCEINLINE Matrix4x4 MtrxOps::multiply<sg::MatrixLayout::eRowMajor, sg::MatrixLayout::eColumnMajor>(const Matrix4x4& m1, const Matrix4x4& m2)
{
	Matrix4x4 result;

	__m128 row0 = m1.m_[0].data;
	__m128 row1 = m1.m_[1].data;
	__m128 row2 = m1.m_[2].data;
	__m128 row3 = m1.m_[3].data;

	unroll_for<4>([&](size_t i)
		{
			__m128 col = m2.m_[i].data;

			__m128 accum = _mm_mul_ps(
				_mm_permute_ps(col, _MM_SHUFFLE(0, 0, 0, 0)),
				row0
			);
			__m128 accum1 = _mm_mul_ps(
				_mm_permute_ps(col, _MM_SHUFFLE(3, 3, 3, 3)),
				row3
			);

			accum = _mm_fmadd_ps(
				_mm_permute_ps(col, _MM_SHUFFLE(1, 1, 1, 1)),
				row1,
				accum
			);
			accum1 = _mm_fmadd_ps(
				_mm_permute_ps(col, _MM_SHUFFLE(2, 2, 2, 2)),
				row2,
				accum1
			);
			
			result.m_[i].data = _mm_add_ps(accum, accum1);
		});
	_MM_TRANSPOSE4_PS(result.m_[0].data, result.m_[1].data, result.m_[2].data, result.m_[3].data);
	return result;
}

template<>
static __FORCEINLINE Matrix4x4 MtrxOps::multiply<sg::MatrixLayout::eColumnMajor, sg::MatrixLayout::eRowMajor>(const Matrix4x4& m1, const Matrix4x4& m2)
{ return multiply<sg::MatrixLayout::eRowMajor, sg::MatrixLayout::eColumnMajor>(m2, m1); }

template<>
static __FORCEINLINE Matrix4x4 MtrxOps::multiply<sg::MatrixLayout::eColumnMajor, sg::MatrixLayout::eColumnMajor>(const Matrix4x4& m1, const Matrix4x4& m2)
{
	Matrix4x4 result;

	__m128 row0 = m1.m_[0].data;
	__m128 row1 = m1.m_[1].data;
	__m128 row2 = m1.m_[2].data;
	__m128 row3 = m1.m_[3].data;
	
	_MM_TRANSPOSE4_PS(row0, row1, row2, row3);

	unroll_for<4>([&](size_t i)
		{
			__m128 col = m2.m_[i].data;

			__m128 accum = _mm_mul_ps(
				_mm_shuffle_ps(col, col, _MM_SHUFFLE(0, 0, 0, 0)),
				row0
			);
			__m128 accum1 = _mm_mul_ps(
				_mm_shuffle_ps(col, col, _MM_SHUFFLE(1, 1, 1, 1)),
				row1
			);

			accum = _mm_fmadd_ps(
				_mm_shuffle_ps(col, col, _MM_SHUFFLE(2, 2, 2, 2)),
				row2,
				accum
			);
			accum1 = _mm_fmadd_ps(
				_mm_shuffle_ps(col, col, _MM_SHUFFLE(3, 3, 3, 3)),
				row3,
				accum1
			);

			result.m_[i].data = _mm_add_ps(accum, accum1);
		});
	return result;
}

Matrix4x4 Matrix4x4::operator*(const Matrix4x4& other)
{ return MtrxOps::multiply<sg::MatrixLayout::eRowMajor, sg::MatrixLayout::eRowMajor>(*this, other); }
Matrix4x4 Matrix4x4::operator*(const Matrix4x4T<Matrix4x4>&other)
{ return MtrxOps::multiply<sg::MatrixLayout::eRowMajor, sg::MatrixLayout::eColumnMajor>(*this, other.t_); }

void Matrix4x4::operator*=(const Matrix4x4 & other)
{ *this = MtrxOps::multiply<sg::MatrixLayout::eRowMajor, sg::MatrixLayout::eRowMajor>(*this, other); }
void Matrix4x4::operator*=(const Matrix4x4T<Matrix4x4>&other)
{ *this = MtrxOps::multiply<sg::MatrixLayout::eRowMajor, sg::MatrixLayout::eColumnMajor>(*this, other.t_); }

Matrix4x4 Matrix4x4T<Matrix4x4>::operator*(const Matrix4x4& other)
{ return MtrxOps::multiply<sg::MatrixLayout::eColumnMajor, sg::MatrixLayout::eRowMajor>(t_, other); }

Matrix4x4 Matrix4x4T<Matrix4x4>::operator*(const Matrix4x4T<Matrix4x4>& other)
{ return MtrxOps::multiply<sg::MatrixLayout::eColumnMajor, sg::MatrixLayout::eColumnMajor>(t_, other.t_); }

template class Matrix4x4T<Matrix4x4>;

consteval Matrix4x4 Matrix4Scale(sg::cFloat3 axis)
{ return Matrix4x4(sg::cFloat4(axis.x, axis.y, axis.z, 1.f)); }

Matrix4x4 Matrix4Scale(sg::Float3 axis)
{ return Matrix4x4(sg::Float4(axis.x, axis.y, axis.z, 1.f)); }
}
