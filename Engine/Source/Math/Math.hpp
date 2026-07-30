#pragma once
#include <DirectXMath.h>

namespace Tron
{
    using Vec2 = DirectX::XMFLOAT2;
    using Vec3 = DirectX::XMFLOAT3;
    using Vec4 = DirectX::XMFLOAT4;
    using Mat4 = DirectX::XMFLOAT4X4;

    inline Vec3 Add(const Vec3& a, const Vec3& b) { return {a.x+b.x,a.y+b.y,a.z+b.z}; }
    inline Vec3 Sub(const Vec3& a, const Vec3& b) { return {a.x-b.x,a.y-b.y,a.z-b.z}; }
    inline Vec3 Mul(const Vec3& v, float s) { return {v.x*s,v.y*s,v.z*s}; }
    inline float Dot(const Vec3& a, const Vec3& b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
    inline float LengthSq(const Vec3& v) { return Dot(v,v); }
}
