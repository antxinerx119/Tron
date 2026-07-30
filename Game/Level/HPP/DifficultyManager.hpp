#pragma once

#include <cstdint>

namespace Tron
{
    class DifficultyManager
    {
    public:
        void Reset() noexcept;
        void SetWave(std::uint32_t wave) noexcept;

        [[nodiscard]] std::uint32_t GetWave() const noexcept;
        [[nodiscard]] std::uint32_t GetEnemyCount() const noexcept;
        [[nodiscard]] float GetEnemySpeedMultiplier() const noexcept;
        [[nodiscard]] float GetSpawnInterval() const noexcept;

    private:
        std::uint32_t m_wave {1};
    };
}
