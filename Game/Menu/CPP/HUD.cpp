#include "../HPP/HUD.hpp"

namespace Tron
{
    void HUD::SetScreenSize(
        const float width,
        const float height
    ) noexcept
    {
        m_crosshair.SetScreenSize(width, height);
    }

    void HUD::SetScore(const std::uint32_t score)
    {
        m_scoreDisplay.SetScore(score);
    }

    void HUD::AddScore(const std::uint32_t amount)
    {
        m_scoreDisplay.AddScore(amount);
    }

    void HUD::ResetScore()
    {
        m_scoreDisplay.Reset();
    }

    void HUD::Render(IUIRenderer& renderer) const
    {
        m_crosshair.Render(renderer);
        m_scoreDisplay.Render(renderer);
    }
}
