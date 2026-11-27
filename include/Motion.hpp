#pragma once
#include "Matrix4x4.hpp"
#include "Matrix3x3.hpp"
#include "Quaternion.hpp"

namespace sg
{
struct Motion
{
    

    static Matrix4x4 compose(const Matrix3x3& m1, const Matrix4x4& m2);
    static Matrix4x4 compose(const Matrix3x3& m1, const Matrix4x4T<Matrix4x4>& m2);
    static Matrix4x4 compose(const Matrix3x3T<Matrix3x3>& m1, const Matrix4x4& m2);
    static Matrix4x4 compose(const Matrix3x3T<Matrix3x3>& m1, const Matrix4x4T<Matrix4x4>& m2);

    static Matrix3x3 quatToMatrix(const sg::Quaternion& q);
    static Matrix4x4 posMatrix(const sg::Float3& position);
    static Matrix4x4 scaleMatrix(const sg::Float3& scale);
    
    static Matrix4x4 rotMatrix(const sg::Float3& angle);
    static Matrix4x4 camMatrix(const Matrix3x3& rotation, const Matrix3x3& translation);
};
}
