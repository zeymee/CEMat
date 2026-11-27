#pragma once
#include "MathExt.hpp"
#include "MathTypes.hpp"
#include <iostream>


namespace sg
{
	inline void printm128f32(__m128& m)
	{
		std::cout << "__m128: "
			<< m.m128_f32[0] << " , " << m.m128_f32[1] << " , " << m.m128_f32[2] << " , " << m.m128_f32[3] <<
			std::endl;
	}

	class Quaternion
	{
		friend class Motion;
		cVector4 v4_;

	private:
		__m128 multiply(const Quaternion& other)
		{
			__m128 q = v4_.data;
			__m128 q2 = other.v4_.data;

			__m128 q_x = _mm_shuffle_ps(q, q, _MM_SHUFFLE(0, 0, 0, 0));
			__m128 q2_wzyx = _mm_shuffle_ps(q2, q2, _MM_SHUFFLE(0, 1, 2, 3));

			__m128 q_mxq2 = _mm_mul_ps(q_x, q2_wzyx);

			__m128 q_wwww = _mm_shuffle_ps(q, q, _MM_SHUFFLE(3, 3, 3, 3));
			__m128 qPart1 = _mm_fmsubadd_ps(q_wwww, q2, q_mxq2);

			__m128 inull = _mm_set_ps1(-0.f);
			__m128 null = _mm_set_ps1(0.f);

			__m128 maskY = _mm_blend_ps(inull, null, 0b0011);

			__m128 q_yyyy = _mm_shuffle_ps(q, q, _MM_SHUFFLE(1, 1, 1, 1));
			__m128 q_iY = _mm_xor_ps(maskY, q_yyyy);
			__m128 q2_zwxy = _mm_shuffle_ps(q2, q2, _MM_SHUFFLE(1, 0, 3, 2));

			__m128 qPart2 = _mm_fmadd_ps(q2_zwxy, q_iY, qPart1);

			__m128 q_zzzz = _mm_shuffle_ps(q, q, _MM_SHUFFLE(2, 2, 2, 2));
			__m128 maskZ = _mm_blend_ps(inull, null, 0b0110);

			__m128 q_iZ = _mm_xor_ps(q_zzzz, maskZ);

			__m128 q2_yxwz = _mm_shuffle_ps(q2, q2, _MM_SHUFFLE(2, 3, 0, 1));
			return _mm_fmadd_ps(q_iZ, q2_yxwz, qPart2);
		}

	public:
		Quaternion() = default;
		Quaternion(__m128 m)
		{ v4_.data = m; }

		consteval Quaternion(float x, float y, float z)
		{
			cFloat3 c(
				cCosf(.5f * x),
				cCosf(.5f * y),
				cCosf(.5f * z));
			cFloat3 s(
				cSinf(.5f * x),
				cSinf(.5f * y),
				cSinf(.5f * z));
			v4_ = cVector4({
				(s.x * c.y * c.z) - (c.x * s.y * s.z),
				(c.x * s.y * c.z) + (s.x * c.y * s.z),
				(c.x * c.y * s.z) - (s.x * s.y * c.z),
				(c.x * c.y * c.z) + (s.x * s.y * s.z)
				});
		}

		Quaternion operator*(const Quaternion& other)
		{
			return multiply(other);
		}

		void operator*=(const Quaternion& other)
		{
			v4_.data = multiply(other);
		}

		void normalize()
		{
			__m128 q = v4_.data;
			__m128 q_2 = _mm_mul_ps(q, q);
			__m128 q_sum = _mm_hadd_ps(q_2, q_2);
			q_sum = _mm_hadd_ps(q_sum, q_sum);
			__m128 q_inv_sqrt = _mm_rsqrt_ps(q_sum);
			q = _mm_mul_ps(q, q_inv_sqrt);
			v4_.data = q;
		}


		void print()
		{
			std::cout << "Quaternion: " <<
				"\nX: " << v4_.x << "\nY: " << v4_.y << "\nZ: " << v4_.z << "\nW: " << v4_.w <<
				std::endl;
		}
	};
}
