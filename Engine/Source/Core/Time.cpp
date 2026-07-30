#include "Core/Time.hpp"
#include <algorithm>

namespace Tron
{
    void Time::Reset()
    {
        m_last = Clock::now();
        m_unscaledDelta = 0.0f;
    }

    void Time::Tick()
    {
        const auto now = Clock::now();
        m_unscaledDelta = std::chrono::duration<float>(now - m_last).count();
        m_last = now;
        m_unscaledDelta = std::clamp(m_unscaledDelta, 0.0f, 0.1f);
    }

    void Time::SetTimeScale(float scale)
    {
        m_timeScale = std::clamp(scale, 0.0f, 4.0f);
    }

    float Time::DeltaTime() const noexcept { return m_unscaledDelta * m_timeScale; }
    float Time::UnscaledDeltaTime() const noexcept { return m_unscaledDelta; }
    float Time::TimeScale() const noexcept { return m_timeScale; }
}
