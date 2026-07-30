#pragma once

#include "GameState.hpp"
#include "../../../Engine/UI/HPP/Text.hpp"

namespace Tron
{
    class GameManager;

    class SplashScreen final : public GameState
    {
    public:
        explicit SplashScreen(GameManager& gameManager);

        void OnEnter() override;
        void OnExit() override;
        void Update(float deltaTime) override;
        void Render(IUIRenderer& renderer) const override;

        [[nodiscard]]
        GameStateType GetType() const noexcept override;

    private:
        GameManager& m_gameManager;
        Text m_title;
        Text m_quote;
        float m_elapsedTime {0.0F};
        float m_duration {2.5F};
    };
}
