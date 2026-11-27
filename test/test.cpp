#pragma once
#include "Matrix4x4.hpp"
#include "Matrix3x3.hpp"

int main()
{
	sg::Matrix3x3 A(
		sg::cFloat3(1.f, 2.f, 3.f),
		sg::cFloat3(4.f, 5.f, 6.f),
		sg::cFloat3(7.f, 8.f, 9.f)
	);
	A.print();

	sg::Matrix3x3 B(
		sg::cFloat3(1.f, 2.f, 3.f),
		sg::cFloat3(4.f, 5.f, 6.f),
		sg::cFloat3(7.f, 8.f, 9.f)
	);
	B.print();

	(A * B).print();

	return 0;
}