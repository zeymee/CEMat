#pragma once

namespace sg
{
	constexpr float pi = 3.14159265358979f;
	constexpr float halfPi = 1.57079632679485f;
	inline consteval float eSinf(float x)
	{
		float x2 = x * x;
		const float f1 = -.1666583f;
		const float f2 = .00831398f;
		const float f3 = -.00018536f;

		return x * (1.f + x2 * (f1 + x2 * (f2 + f3 * x2)));
	}

	inline consteval float eCosf(float x)
	{
		float x2 = x * x;
		const float f1 = -.4999927f;
		const float f2 = .0416468f;
		const float f3 = -.0013855f;

		return 1.f + x2 * (f1 + x2 * (f2 + f3 * x2));
	}

	consteval float floorf(float x)
	{
		int i = static_cast<int>(x);
		if (x < 0 && static_cast<float>(i) != x)
			return static_cast<float>(i - 1);
		return static_cast<float>(i);
	}

	consteval float cSinf(float x)
	{
		constexpr float quatPi = halfPi / 2;
		int quad = static_cast<int>(sg::floorf(x / halfPi));
		float x_ = x - quad * halfPi;

		int q = quad % 4;
		if (q < 0) q += 4;

		switch (q)
		{
		case 0:
			if (x_ > quatPi) return eCosf(halfPi - x_);
			else return eSinf(x_);
		case 1:
			if (x_ > quatPi) return eSinf(halfPi - x_);
			else return eCosf(x_);
		case 2:
			if (x_ > quatPi) return -eCosf(halfPi - x_);
			else return -eSinf(x_);
		case 3:
			if (x_ > quatPi) return -eSinf(halfPi - x_);
			else return -eCosf(x_);
		default: return 0.f;
		}
	}

	consteval float cCosf(float x)
	{
		constexpr float quatPi = halfPi / 2.f;
		int quad = static_cast<int>(sg::floorf(x / (pi / 2.f)));
		float x_ = x - quad * (pi / 2.f);

		int q = quad % 4;
		if (q < 0) q += 4;

		switch (q)
		{
		case 0:
			if (x_ > quatPi) return eSinf(halfPi - x_);
			else return eCosf(x_);
		case 1:
			if (x_ > quatPi) return -eCosf(x_ - halfPi);
			else return -eSinf(x_);
		case 2:
			if (x_ > quatPi) return -eSinf(halfPi - x_);
			else return -eCosf(x_);
		case 3:
			if (x_ > quatPi) return eSinf(x_);
			else return eCosf(halfPi - x_);
		default: return 0.f;
		}
	}
}
