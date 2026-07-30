#pragma once
#include "Math/Math.hpp"
#include <optional>
#include <cmath>

namespace Tron
{
    struct SphereCollider
    {
        Vec3 center {};
        float radius {1.0f};
    };

    struct Ray
    {
        Vec3 origin {};
        Vec3 direction {0.0f, 0.0f, 1.0f};
    };

    inline bool Intersects(const SphereCollider& a, const SphereCollider& b)
    {
        const Vec3 d = Sub(a.center, b.center);
        const float r = a.radius + b.radius;
        return LengthSq(d) <= r * r;
    }

    inline std::optional<float> Raycast(const Ray& ray, const SphereCollider& sphere)
    {
        const Vec3 oc = Sub(ray.origin, sphere.center);
        const float b = Dot(oc, ray.direction);
        const float c = Dot(oc, oc) - sphere.radius * sphere.radius;
        const float h = b*b - c;
        if (h < 0.0f) return std::nullopt;
        const float t = -b - std::sqrt(h);
        return t >= 0.0f ? std::optional<float>(t) : std::nullopt;
    }
}
