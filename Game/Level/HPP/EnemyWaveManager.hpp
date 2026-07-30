#pragma once

#include "DifficultyManager.hpp"

#include <cstdint>

namespace Tron
{
    class EnemyWaveManager
    {
    public:
        void Start();
        void Update(float deltaTime);

        [[nodiscard]] bool ShouldSpawnEnemy();
        void NotifyEnemyDestroyed();

        [[nodiscard]] bool IsWaveComplete() const noexcept;
        [[nodiscard]] std::uint32_t GetCurrentWave() const noexcept;
        [[nodiscard]] std::uint32_t GetAliveEnemies() const noexcept;

    private:
        void BeginNextWave();

        DifficultyManager m_difficulty;
        float m_spawnTimer {0.0F};
        std::uint32_t m_spawnedEnemies {0};
        std::uint32_t m_aliveEnemies {0};
        bool m_spawnRequested {false};
    };
}
