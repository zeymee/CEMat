#pragma once
#include <immintrin.h>
#include <cstdint>

namespace sg
{
	struct Point
	{
		Point(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
		int x, y;
	};

	struct Float2
	{
		Float2(float x_ = 0.f, float y_ = 0.f) : x(x_), y(y_) {}
		float x, y;
	};

	struct Float3 : public Float2
	{
		Float3(float x_  = 0.f, float y_ = 0.f, float z_ = 0.f) : Float2(x_, y_), z(z_) {}
		float z;
	};

	struct Float4 : public Float3
	{
		Float4() : Float3(), w(0) {}
		Float4(float x_ = 0.f, float y_ = 0.f, float z_ = 0.f, float w_ = 0.f) : Float3(x_, y_, z_), w(w_) {}
		float w;
	};

	union Vector4
	{
		Vector4() : data(_mm_setzero_ps()) {}
		Vector4(Float4 f4) : data(_mm_set_ps(f4.x, f4.y, f4.z, f4.w)) {}

		__m128 data;
		struct { float x, y, z, w; };
	};

	struct cFloat2
	{
		consteval cFloat2() : x(0), y(0) {}
		consteval cFloat2(float x_, float y_) : x(x_), y(y_) {}
		const float x, y;
	};

	struct cFloat3 : cFloat2
	{
		consteval cFloat3() : cFloat2(), z(0) {}
		consteval cFloat3(float x_, float y_, float z_) : cFloat2(x_, y_), z(z_) {}
		const float z;
	};

	struct alignas(16) cFloat4 : public cFloat3
	{
		consteval cFloat4() : cFloat3(), w(0) {}
		consteval cFloat4(float x_, float y_, float z_, float w_) : cFloat3(x_, y_, z_), w(w_) {}

		const float w;
	};

	union alignas(16) cVector4
	{
		consteval cVector4() { x = 0, y = 0, z = 0, w = 0; }
		consteval cVector4(cFloat4 f4) { x = f4.x, y = f4.y, z = f4.z, w = f4.w; }

		void operator=(Float4 f4) { x = f4.x, y = f4.y, z = f4.z, w = f4.w; }

		__m128 data;
		struct { float x, y, z, w; };
	};

	struct AxisAngle : public cFloat3 { };

	enum class MatrixLayout
	{
		eRowMajor,
		eColumnMajor
	};

	struct UMat
	{ uint32_t data[16]; };
}