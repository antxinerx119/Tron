#include "../HPP/ScoreDisplay.hpp"

#include <string>

namespace Tron
{
    ScoreDisplay::ScoreDisplay()
    {
        m_text.SetPosition({30.0F, 30.0F});
        m_text.SetScale(1.2F);
        m_text.SetColor({0.0F, 1.0F, 1.0F, 1.0F});
        RefreshText();
    }

    void ScoreDisplay::SetScore(const std::uint32_t score)
    {
        m_score = score;
        RefreshText();
    }

    void ScoreDisplay::AddScore(const std::uint32_t amount)
    {
        m_score += amount;
        RefreshText();
    }

    void ScoreDisplay::Reset()
    {
        m_score = 0;
        RefreshText();
    }

    std::uint32_t ScoreDisplay::GetScore() const noexcept
    {
        return m_score;
    }

    void ScoreDisplay::Render(IUIRenderer& renderer) const
    {
        m_text.Render(renderer);
    }

    void ScoreDisplay::RefreshText()
    {
        m_text.SetText("SCORE : " + std::to_string(m_score));
    }
}
