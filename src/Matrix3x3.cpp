#include "Matrix3x3.hpp"

namespace sg
{
struct Mtrx3x3Ops
{
    template<sg::MatrixLayout l1, sg::MatrixLayout l2>
    static __FORCEINLINE Matrix3x3 multiply(const Matrix3x3& m1, const Matrix3x3& m2);

    template<>
    static __FORCEINLINE Matrix3x3 multiply<sg::MatrixLayout::eRowMajor, sg::MatrixLayout::eRowMajor>(const Matrix3x3& m1, const Matrix3x3& m2)
    {
		Matrix3x3 result;

		__m128 row0 = m2.m_[0].data;
		__m128 row1 = m2.m_[1].data;
		__m128 row2 = m2.m_[2].data;
		__m128 row3 = _mm_setzero_ps();

		_MM_TRANSPOSE4_PS(row0, row1, row2, row3);

		unroll_for<3>([&](size_t i)
			{
				__m128 col = m1.m_[i].data;

				__m128 accum = _mm_mul_ps(
					_mm_shuffle_ps(col, col, _MM_SHUFFLE(3, 0, 0, 0)),
					row0
				);
				accum = _mm_fmadd_ps(
					_mm_shuffle_ps(col, col, _MM_SHUFFLE(1, 1, 1, 1)),
					row1,
					accum
				);
				result.m_[i].data = _mm_fmadd_ps(
					_mm_shuffle_ps(col, col, _MM_SHUFFLE(2, 2, 2, 2)),
					row2,
					accum
				);
			});
		return result;
    }

    template<>
    static __FORCEINLINE Matrix3x3 multiply<sg::MatrixLayout::eRowMajor, sg::MatrixLayout::eColumnMajor>(const Matrix3x3& m1, const Matrix3x3& m2)
    {
                Matrix3x3 result;

        __m128 row0 = m2.m_[0].data;
        __m128 row1 = m2.m_[1].data;
        __m128 row2 = m2.m_[2].data;
        __m128 row3 = _mm_setzero_ps();

        unroll_for<3>([&](size_t i )
            {
                __m128 col = m1.m_[i].data;
                result.m_[i].data = _mm_add_ps(
                    _mm_fmadd_ps(
                        _mm_permute_ps(col, _MM_SHUFFLE(3, 0, 0, 0)),
                        row0,
                        _mm_mul_ps(
                            _mm_permute_ps(col, _MM_SHUFFLE(3, 1, 1, 1)),
                            row1
                        )
                    ),
                    _mm_fmadd_ps(
                        _mm_permute_ps(col, _MM_SHUFFLE(3, 2, 2, 2)),
                        row2,
                        _mm_mul_ps(
                            _mm_permute_ps(col, _MM_SHUFFLE(3, 3, 3, 3)),
                            row3
                        )
                    )
                );
            });        
        return result;
    }

    template<>
    static __FORCEINLINE Matrix3x3 multiply<sg::MatrixLayout::eColumnMajor, sg::MatrixLayout::eRowMajor>(const Matrix3x3& m1, const Matrix3x3& m2)
    { return multiply<sg::MatrixLayout::eRowMajor, sg::MatrixLayout::eColumnMajor>(m2, m1); }

    template<>
    static __FORCEINLINE Matrix3x3 multiply<sg::MatrixLayout::eColumnMajor, sg::MatrixLayout::eColumnMajor>(const Matrix3x3& m1, const Matrix3x3& m2)
    {
        Matrix3x3 result;
        __m128 col0 = m2.m_[0].data;
        __m128 col1 = m2.m_[1].data;
        __m128 col2 = m2.m_[2].data;
        __m128 col3 = _mm_setzero_ps();

        _MM_TRANSPOSE4_PS(col0, col1, col2, col3);

        unroll_for<3>([&](size_t i )
            {
                __m128 col = m1.m_[i].data;
                result.m_[i].data = _mm_add_ps(
                    _mm_fmadd_ps(
                        _mm_shuffle_ps(col, col, _MM_SHUFFLE(0, 0, 0, 0)),
                        col0,
                        _mm_mul_ps(
                            _mm_shuffle_ps(col, col, _MM_SHUFFLE(1, 1, 1, 1)),
                            col1
                        )
                    ),
                    _mm_fmadd_ps(
                        _mm_shuffle_ps(col, col, _MM_SHUFFLE(2, 2, 2, 2)),
                        col2,
                        _mm_mul_ps(_mm_shuffle_ps(col, col, _MM_SHUFFLE(3, 3, 3, 3)), col3)
                    )
                );
            });

        return result;
    }
};

Matrix3x3 Matrix3x3::operator*(const Matrix3x3 &other) const
{ return Mtrx3x3Ops::multiply<sg::MatrixLayout::eRowMajor, sg::MatrixLayout::eRowMajor>(*this, other); }

Matrix3x3 Matrix3x3::operator*(const Matrix3x3T<Matrix3x3> &other) const
{ return Mtrx3x3Ops::multiply<sg::MatrixLayout::eRowMajor, sg::MatrixLayout::eColumnMajor>(*this, other.t_); }

Matrix3x3 Matrix3x3::invert() const
{
    Matrix3x3 result;

    __m128 row2 = m_[2].data;

    __m128 col0 = m_[0].data;
    __m128 col1 = m_[1].data;
    __m128 col2 = m_[2].data;
    __m128 col3 = _mm_setzero_ps();
    _MM_TRANSPOSE4_PS(col0, col1, col2, col3);

    __m128 inter0 = _mm_permute_ps(col0, _MM_SHUFFLE(3, 1, 0, 2)); // 1
    __m128 inter1 = _mm_permute_ps(col1, _MM_SHUFFLE(3, 0, 2, 1)); // 1
    __m128 inter2 = _mm_permute_ps(col2, _MM_SHUFFLE(3, 1, 0, 2)); // 1

    // Vec0 pass

    // 2. high pass
    __m128 inter0hp0 = _mm_permute_ps(col2, _MM_SHUFFLE(3, 0, 2, 1)); // 1
    __m128 inter0hp1 = _mm_permute_ps(col1, _MM_SHUFFLE(3, 1, 0, 2)); // 1

    __m128 inter0hp = _mm_mul_ps(inter0hp0, inter0hp1); // 2
    __m128 interVec0 = _mm_fmsub_ps(inter2, inter1, inter0hp); // 3

    // Vec1 pass
    __m128 inter1lp1 = _mm_permute_ps(col2, _MM_SHUFFLE(3, 0, 2, 1)); // 1
    __m128 inter1hp1 = _mm_permute_ps(col0, _MM_SHUFFLE(3, 0, 2, 1)); // 1

    __m128 interVec1hp = _mm_mul_ps(inter2, inter1hp1); // 2
    __m128 interVec1 = _mm_fmsub_ps(inter0, inter1lp1, interVec1hp); // 3

    // Vec2 pass

    __m128 inter2lp0 = _mm_permute_ps(col0, _MM_SHUFFLE(3, 1, 0, 2)); // 1
    __m128 inter2lp1 = _mm_permute_ps(col1, _MM_SHUFFLE(3, 1, 0, 2)); // 1

    __m128 inter2hp = _mm_mul_ps(inter0, inter1); // 2
    __m128 interVec2 = _mm_fmsub_ps(inter2lp0, inter2lp1, inter2hp); // 3

    // print interVec for debugging
    std::cout << "interVec0: " << interVec0.m128_f32[0] << " " << interVec0.m128_f32[1] << " " << interVec0.m128_f32[2] << " " << interVec0.m128_f32[3] << std::endl;
    std::cout << "interVec1: " << interVec1.m128_f32[0] << " " << interVec1.m128_f32[1] << " " << interVec1.m128_f32[2] << " " << interVec1.m128_f32[3] << std::endl;
    std::cout << "interVec2: " << interVec2.m128_f32[0] << " " << interVec2.m128_f32[1] << " " << interVec2.m128_f32[2] << " " << interVec2.m128_f32[3] << std::endl;

    __m128 det2 = _mm_mul_ps(row2, interVec2); // 4
    __m128 det1 = _mm_permute_ps(row2, _MM_SHUFFLE(3, 0, 2, 1)); // 1
    __m128 det0 = _mm_permute_ps(row2, _MM_SHUFFLE(3, 1, 0, 2)); // 1

    __m128 det = _mm_add_ps(_mm_add_ps(det0, det1), det2); // 5 6 
    __m128 invDet = _mm_rcp_ps(det); // 7

    result.m_[0].data = _mm_mul_ps(interVec0, invDet);
    result.m_[1].data = _mm_mul_ps(interVec1, invDet);
    result.m_[2].data = _mm_mul_ps(interVec2, invDet);

    _MM_TRANSPOSE4_PS(result.m_[0].data, result.m_[1].data, result.m_[2].data, _mm_setzero_ps());
    return result;
}
}
