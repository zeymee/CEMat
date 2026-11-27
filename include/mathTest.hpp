#pragma once
#include "MathTypes.hpp"

template<size_t N, typename F>
constexpr void unroll_for(F&& f)
{
	if constexpr (N > 0)
	{
		unroll_for<N - 1>(f);
		f(N - 1);
	}
}