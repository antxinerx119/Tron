#include "../HPP/EnemyWaveManager.hpp"

namespace Tron
{
    void EnemyWaveManager::Start()
    {
        m_difficulty.Reset();
        m_spawnTimer = 0.0F;
        m_spawnedEnemies = 0;
        m_spawnRequested = false;
    }

    void EnemyWaveManager::Update(
        const float deltaTime,
        const std::uint32_t aliveEnemies
    )
    {
        const std::uint32_t targetCount =
            m_difficulty.GetEnemyCount();

        if (m_spawnedEnemies < targetCount)
        {
            m_spawnTimer += deltaTime;

            if (m_spawnTimer >= m_difficulty.GetSpawnInterval())
            {
                m_spawnTimer = 0.0F;
                ++m_spawnedEnemies;
                m_spawnRequested = true;
            }
        }
        else if (aliveEnemies == 0U)
        {
            BeginNextWave();
        }
    }

    bool EnemyWaveManager::ShouldSpawnEnemy()
    {
        const bool requested = m_spawnRequested;
        m_spawnRequested = false;
        return requested;
    }

    bool EnemyWaveManager::IsWaveComplete(
        const std::uint32_t aliveEnemies
    ) const noexcept
    {
        return m_spawnedEnemies >= m_difficulty.GetEnemyCount()
            && aliveEnemies == 0U;
    }

    std::uint32_t EnemyWaveManager::GetCurrentWave() const noexcept
    {
        return m_difficulty.GetWave();
    }

    float EnemyWaveManager::GetEnemySpeedMultiplier() const noexcept
    {
        return m_difficulty.GetEnemySpeedMultiplier();
    }

    void EnemyWaveManager::BeginNextWave()
    {
        m_difficulty.SetWave(m_difficulty.GetWave() + 1U);
        m_spawnTimer = 0.0F;
        m_spawnedEnemies = 0U;
        m_spawnRequested = false;
    }
}
