#include "Motion.hpp"

namespace sg
{
Matrix4x4 Motion::compose(const Matrix3x3 &m1, const Matrix4x4 &m2)
{
    Matrix4x4 r;
    r.m_[0].data = _mm_add_ps(m2.m_[0].data, m1.m_[0].data);
    r.m_[1].data = _mm_add_ps(m2.m_[1].data, m1.m_[1].data);
    r.m_[2].data = _mm_add_ps(m2.m_[2].data, m1.m_[2].data);
    r.m_[3].data = _mm_add_ps(m2.m_[3].data, m1.m_[3].data);
    return r;
}

Matrix4x4 Motion::compose(const Matrix3x3 &m1, const Matrix4x4T<Matrix4x4> &m2)
{
    Matrix4x4 r;
    r.m_[0].data = m2.t_.m_[0].data;
    r.m_[1].data = m2.t_.m_[1].data;
    r.m_[2].data = m2.t_.m_[2].data;
    r.m_[3].data = m2.t_.m_[3].data;
    _MM_TRANSPOSE4_PS(r.m_[0].data, r.m_[1].data, r.m_[2].data, r.m_[3].data);
    r.m_[0].data = _mm_add_ps(r.m_[0].data, m1.m_[0].data);
    r.m_[1].data = _mm_add_ps(r.m_[1].data, m1.m_[1].data);
    r.m_[2].data = _mm_add_ps(r.m_[2].data, m1.m_[2].data);
    r.m_[3].data = _mm_add_ps(r.m_[3].data, m1.m_[3].data);
    return r;
}

Matrix4x4 Motion::compose(const Matrix3x3T<Matrix3x3> &m1, const Matrix4x4 &m2)
{
    Matrix4x4 r;
    r.m_[0].data = m1.t_.m_[0].data;
    r.m_[1].data = m1.t_.m_[1].data;
    r.m_[2].data = m1.t_.m_[2].data;
    r.m_[3].data = m1.t_.m_[3].data;
    _MM_TRANSPOSE4_PS(r.m_[0].data, r.m_[1].data, r.m_[2].data, r.m_[3].data);
    r.m_[0].data = _mm_add_ps(r.m_[0].data, m2.m_[0].data);
    r.m_[1].data = _mm_add_ps(r.m_[1].data, m2.m_[1].data);
    r.m_[2].data = _mm_add_ps(r.m_[2].data, m2.m_[2].data);
    r.m_[3].data = _mm_add_ps(r.m_[3].data, m2.m_[3].data);
    return r;
}
Matrix4x4 Motion::compose(const Matrix3x3T<Matrix3x3> &m1, const Matrix4x4T<Matrix4x4> &m2)
{
    Matrix4x4 r;
    r.m_[0].data = _mm_add_ps(m1.t_.m_[0].data, m2.t_.m_[0].data);
    r.m_[1].data = _mm_add_ps(m1.t_.m_[1].data, m2.t_.m_[1].data);
    r.m_[2].data = _mm_add_ps(m1.t_.m_[2].data, m2.t_.m_[2].data);
    r.m_[3].data = _mm_add_ps(m1.t_.m_[3].data, m2.t_.m_[3].data);
    _MM_TRANSPOSE4_PS(r.m_[0].data, r.m_[1].data, r.m_[2].data, r.m_[3].data);
    return r;
}
Matrix3x3 Motion::quatToMatrix(const sg::Quaternion &q)
{
    __m128 qVec = q.v4_.data;

    // [x, y, z, w] -> [x, x, x, x]
    __m128 xxxx = _mm_shuffle_ps(qVec, qVec, _MM_SHUFFLE(0, 0, 0, 0));
    // [x, y, z, w] -> [y, y, y, y]
    __m128 yyyy = _mm_shuffle_ps(qVec, qVec, _MM_SHUFFLE(1, 1, 1, 1));
    // [x, y, z, w] -> [z, z, z, z]
    __m128 zzzz = _mm_shuffle_ps(qVec, qVec, _MM_SHUFFLE(2, 2, 2, 2));

    __m128 xq = _mm_mul_ps(xxxx, qVec);
    __m128 yq = _mm_mul_ps(yyyy, qVec);
    __m128 zq = _mm_mul_ps(zzzz, qVec);

    // [xq, yq] -> [xx, xx, yy, yy]
    __m128 diagLeftBase = _mm_shuffle_ps(xq, yq, _MM_SHUFFLE(1, 1, 0, 0));
    // [xx, xx, yy, yy] -> [yy, xx, xx, xx]
    __m128 diagLeft = _mm_shuffle_ps(diagLeftBase, diagLeftBase, _MM_SHUFFLE(0, 0, 0, 2));
    // [yq, zq] -> [yy, yy, zz, zz]
    __m128 diagRightBase = _mm_shuffle_ps(yq, zq, _MM_SHUFFLE(2, 2, 1, 1));
    // [yy, yy, zz, zz] -> [zz, zz, yy, yy]
    __m128 diagRight = _mm_shuffle_ps(diagRightBase, diagRightBase, _MM_SHUFFLE(1, 1, 2, 2));

    __m128 qDiag = _mm_add_ps(diagLeft, diagRight);
    qDiag = _mm_add_ps(qDiag, qDiag);
    qDiag = _mm_sub_ps(_mm_set1_ps(1.f), qDiag);
    qDiag = _mm_blend_ps(qDiag, _mm_setzero_ps(), 0b1000);

    // [xq, yq] -> [xy, xz, yz, xy]
    __m128 cross = _mm_shuffle_ps(xq, yq, _MM_SHUFFLE(1, 2, 2, 1));
    // [xq, yq] -> [xw, xw, yw, yw]
    __m128 weighted = _mm_shuffle_ps(xq, yq, _MM_SHUFFLE(3, 3, 3, 3));
    // [zq] -> [zw, zw, zw, zw]
    __m128 zw = _mm_shuffle_ps(zq, zq, _MM_SHUFFLE(3, 3, 3, 3));
    weighted = _mm_blend_ps(weighted, zw, 0b0001);
    // [zw, xw, yw, yw] -> [zw, yw, xw, yw]
    weighted = _mm_shuffle_ps(weighted, weighted, _MM_SHUFFLE(3, 1, 2, 0));

    __m128 tmp0 = _mm_fmaddsub_ps(cross, _mm_set1_ps(1.f), weighted);
    __m128 tmp1 = _mm_fmsubadd_ps(cross, _mm_set1_ps(1.f), weighted);
    tmp0 = _mm_add_ps(tmp0, tmp0);
    tmp1 = _mm_add_ps(tmp1, tmp1);

    Matrix3x3 r;
    // [tmp0] -> [tmp0[0], tmp0[0], tmp0[1], tmp0[0]]
    __m128 row0 = _mm_shuffle_ps(tmp0, tmp0, _MM_SHUFFLE(0, 1, 0, 0));
    // [tmp1, tmp0] -> [tmp1[0], tmp1[0], tmp0[2], tmp0[0]]
    __m128 row1 = _mm_shuffle_ps(tmp1, tmp0, _MM_SHUFFLE(0, 2, 0, 0));
    // [tmp1] -> [tmp1[1], tmp1[2], tmp1[0], tmp1[0]]
    __m128 row2 = _mm_shuffle_ps(tmp1, tmp1, _MM_SHUFFLE(0, 0, 2, 1));

    r.m_[0].data = _mm_blend_ps(row0, qDiag, 0b1001);
    r.m_[1].data = _mm_blend_ps(row1, qDiag, 0b1010);
    r.m_[2].data = _mm_blend_ps(row2, qDiag, 0b1100);
    return r;
}
}
