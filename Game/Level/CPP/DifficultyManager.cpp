#include "../HPP/DifficultyManager.hpp"

#include <algorithm>

namespace Tron
{
    void DifficultyManager::Reset() noexcept
    {
        m_wave = 1;
    }

    void DifficultyManager::SetWave(const std::uint32_t wave) noexcept
    {
        m_wave = std::max(1U, wave);
    }

    std::uint32_t DifficultyManager::GetWave() const noexcept
    {
        return m_wave;
    }

    std::uint32_t DifficultyManager::GetEnemyCount() const noexcept
    {
        return 4U + (m_wave * 2U);
    }

    float DifficultyManager::GetEnemySpeedMultiplier() const noexcept
    {
        return 1.0F + static_cast<float>(m_wave - 1U) * 0.12F;
    }

    float DifficultyManager::GetSpawnInterval() const noexcept
    {
        return std::max(
            0.35F,
            1.5F - static_cast<float>(m_wave - 1U) * 0.08F
        );
    }
}
