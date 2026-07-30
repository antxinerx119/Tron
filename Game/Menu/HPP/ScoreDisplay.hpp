#pragma once

#include "../../../Engine/UI/HPP/Text.hpp"

#include <cstdint>

namespace Tron
{
    class ScoreDisplay
    {
    public:
        ScoreDisplay();

        void SetScore(std::uint32_t score);
        void AddScore(std::uint32_t amount);
        void Reset();

        [[nodiscard]]
        std::uint32_t GetScore() const noexcept;

        void Render(IUIRenderer& renderer) const;

    private:
        void RefreshText();

        std::uint32_t m_score {0};
        Text m_text;
    };
}
