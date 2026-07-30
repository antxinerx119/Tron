#pragma once

#include "Crosshair.hpp"
#include "ScoreDisplay.hpp"

#include <cstdint>

namespace Tron
{
    class HUD
    {
    public:
        HUD() = default;

        void SetScreenSize(float width, float height) noexcept;
        void SetScore(std::uint32_t score);
        void AddScore(std::uint32_t amount);
        void ResetScore();

        void Render(IUIRenderer& renderer) const;

    private:
        Crosshair m_crosshair;
        ScoreDisplay m_scoreDisplay;
    };
}
