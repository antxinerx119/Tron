#pragma once
#include "Math/Math.hpp"
#include <vector>
#include <random>

namespace Tron
{
    struct Particle
    {
        Vec3 position {};
        Vec3 velocity {};
        float life {0.0f};
    };

    class ParticleSystem
    {
    public:
        void Emit(const Vec3& origin, int count)
        {
            std::uniform_real_distribution<float> d(-1.0f,1.0f);
            for (int i=0;i<count;++i)
                m_particles.push_back({origin,{d(m_rng)*5.0f,d(m_rng)*5.0f,d(m_rng)*5.0f},1.0f});
        }

        void Update(float dt)
        {
            for (auto& p : m_particles)
            {
                p.life -= dt;
                p.position = Add(p.position, Mul(p.velocity,dt));
            }
            std::erase_if(m_particles, [](const Particle& p){return p.life<=0.0f;});
        }

        [[nodiscard]] const std::vector<Particle>& Particles() const noexcept { return m_particles; }

    private:
        std::vector<Particle> m_particles;
        std::mt19937 m_rng {std::random_device{}()};
    };
}
