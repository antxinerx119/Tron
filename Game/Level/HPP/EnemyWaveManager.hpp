#pragma once

#include "DifficultyManager.hpp"

#include <cstdint>

namespace Tron
{
    class EnemyWaveManager
    {
    public:
        void Start();
        void Update(float deltaTime, std::uint32_t aliveEnemies);

        [[nodiscard]] bool ShouldSpawnEnemy();

        [[nodiscard]] bool IsWaveComplete(
            std::uint32_t aliveEnemies
        ) const noexcept;
        [[nodiscard]] std::uint32_t GetCurrentWave() const noexcept;
        [[nodiscard]] float GetEnemySpeedMultiplier() const noexcept;

    private:
        void BeginNextWave();

        DifficultyManager m_difficulty;
        float m_spawnTimer {0.0F};
        std::uint32_t m_spawnedEnemies {0};
        bool m_spawnRequested {false};
    };
}
