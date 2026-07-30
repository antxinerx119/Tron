#include "../HPP/SplashScreen.hpp"
#include "../HPP/GameManager.hpp"

namespace Tron
{
    SplashScreen::SplashScreen(GameManager& gameManager)
        : m_gameManager(gameManager)
    {
        m_title.SetText("TRON");
        m_title.SetPosition({820.0F, 420.0F});
        m_title.SetScale(3.0F);

        m_quote.SetText("Le paradoxe de la perfection, c'est qu'on ne l'atteint jamais...");
        m_quote.SetPosition({520.0F, 540.0F});
        m_quote.SetScale(0.8F);
    }

    void SplashScreen::OnEnter()
    {
        m_elapsedTime = 0.0F;
    }

    void SplashScreen::OnExit()
    {
    }

    void SplashScreen::Update(const float deltaTime)
    {
        m_elapsedTime += deltaTime;

        if (m_elapsedTime >= m_duration)
        {
            m_gameManager.ChangeState(GameStateType::MainMenu);
        }
    }

    void SplashScreen::Render(IUIRenderer& renderer) const
    {
        m_title.Render(renderer);
        m_quote.Render(renderer);
    }

    GameStateType SplashScreen::GetType() const noexcept
    {
        return GameStateType::Splash;
    }
}
