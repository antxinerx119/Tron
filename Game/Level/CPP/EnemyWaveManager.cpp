#include "../HPP/EnemyWaveManager.hpp"

namespace Tron
{
    void EnemyWaveManager::Start()
    {
        m_difficulty.Reset();
        m_spawnTimer = 0.0F;
        m_spawnedEnemies = 0;
        m_aliveEnemies = 0;
        m_spawnRequested = false;
    }

    void EnemyWaveManager::Update(const float deltaTime)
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
                ++m_aliveEnemies;
                m_spawnRequested = true;
            }
        }
        else if (m_aliveEnemies == 0U)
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

    void EnemyWaveManager::NotifyEnemyDestroyed()
    {
        if (m_aliveEnemies > 0U)
        {
            --m_aliveEnemies;
        }
    }

    bool EnemyWaveManager::IsWaveComplete() const noexcept
    {
        return m_spawnedEnemies >= m_difficulty.GetEnemyCount()
            && m_aliveEnemies == 0U;
    }

    std::uint32_t EnemyWaveManager::GetCurrentWave() const noexcept
    {
        return m_difficulty.GetWave();
    }

    std::uint32_t EnemyWaveManager::GetAliveEnemies() const noexcept
    {
        return m_aliveEnemies;
    }

    void EnemyWaveManager::BeginNextWave()
    {
        m_difficulty.SetWave(m_difficulty.GetWave() + 1U);
        m_spawnTimer = 0.0F;
        m_spawnedEnemies = 0U;
        m_spawnRequested = false;
    }
}
