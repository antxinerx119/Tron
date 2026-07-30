#pragma once
#include "Engine.hpp"
#include "Particles/ParticleSystem.hpp"
#include "Physics/Collision.hpp"
#include "Physics/SpatialGrid.hpp"
#include <vector>
#include <random>

namespace TronGame
{
    enum class State { Splash, Menu, Playing, Win, Lose };

    struct Enemy
    {
        Tron::Vec3 position {};
        float speed {4.0f};
        float radius {1.0f};
        bool alive {true};
    };

    struct Projectile
    {
        Tron::Vec3 position {};
        Tron::Vec3 velocity {};
        float life {3.0f};
        bool alive {true};
    };

    class GameApp
    {
    public:
        bool Initialize();
        int Run();

    private:
        void ResetGame();
        void Update(float dt);
        void UpdateMenu();
        void UpdatePlaying(float dt);
        void SpawnEnemy();
        void Shoot();
        void ResolveCollisions();
        void Render();
        void RenderWorld();
        void RenderUI();

        Tron::Engine m_engine;
        Tron::Camera m_camera;
        Tron::ParticleSystem m_particles;
        Tron::SpatialGrid m_grid {8.0f};

        State m_state {State::Splash};
        float m_stateTimer {0.0f};
        float m_spawnTimer {0.0f};
        float m_shootCooldown {0.0f};
        int m_score {0};
        int m_health {5};
        int m_wave {1};
        int m_kills {0};

        std::vector<Enemy> m_enemies;
        std::vector<Projectile> m_projectiles;
        std::mt19937 m_rng {std::random_device{}()};
    };
}
