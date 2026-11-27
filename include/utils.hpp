#pragma once
#include <iostream>
#include <type_traits>
#include <array>

#if defined(__GNUC__) || defined(__clang__)
#define __FORCEINLINE inline __attribute__((always_inline))
#else
#define __FORCEINLINE __forceinline
#endif

template<size_t N, typename F>
constexpr void unroll_for(F&& f)
{
	if constexpr (N > 0)
	{
		unroll_for<N - 1>(f);
		f(N - 1);
	}
}
