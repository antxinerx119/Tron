#pragma once
#include "Core/Export.hpp"
#include <chrono>

namespace Tron
{
    class TRON_API Time
    {
    public:
        void Reset();
        void Tick();
        void SetTimeScale(float scale);
        [[nodiscard]] float DeltaTime() const noexcept;
        [[nodiscard]] float UnscaledDeltaTime() const noexcept;
        [[nodiscard]] float TimeScale() const noexcept;

    private:
        using Clock = std::chrono::steady_clock;
        Clock::time_point m_last {Clock::now()};
        float m_unscaledDelta {0.0f};
        float m_timeScale {1.0f};
    };
}
