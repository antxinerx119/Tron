#include "../HPP/TronGame.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <limits>
#include <string>

namespace Tron
{
    void TronGame::Initialize()
    {
        m_status.SetPosition({30.0F, 80.0F});
        m_status.SetScale(0.75F);

        m_hint.SetText("SOURIS : VISER    CLIC : TIRER    R : RECOMMENCER");
        m_hint.SetPosition({30.0F, 1020.0F});
        m_hint.SetScale(0.7F);

        m_feedback.SetPosition({30.0F, 950.0F});
        m_feedback.SetScale(0.9F);
        m_feedback.SetVisible(false);

        m_gameManager.Initialize();
        m_previousState = m_gameManager.GetCurrentStateType();
    }

    void TronGame::Update(
        const float deltaTime,
        const GameInput& input
    )
    {
        m_gameManager.Update(deltaTime);

        const GameStateType stateBeforeMouse =
            m_gameManager.GetCurrentStateType();
        m_gameManager.ProcessMouse(
            input.mouseX,
            input.mouseY,
            input.leftButtonDown,
            input.leftButtonPressed
        );

        GameStateType currentState = m_gameManager.GetCurrentStateType();

        if (currentState == GameStateType::Playing &&
            m_previousState != GameStateType::Playing)
        {
            ResetGameplay(false);
        }

        if (!m_gameManager.IsRunning())
        {
            m_previousState = m_gameManager.GetCurrentStateType();
            return;
        }

        if (currentState == GameStateType::Playing &&
            input.windowActive && input.restartPressed)
        {
            ResetGameplay(true);
        }

        if (currentState == GameStateType::Playing && input.windowActive)
        {
            UpdateCamera(deltaTime, input);
            m_waves.Update(
                deltaTime,
                static_cast<std::uint32_t>(m_enemies.size())
            );

            if (m_waves.ShouldSpawnEnemy())
            {
                const auto& spawnPoints = m_level.GetEnemySpawnPoints();
                if (!spawnPoints.empty())
                {
                    m_enemies.push_back({
                        spawnPoints[
                            m_nextSpawnPoint % spawnPoints.size()
                        ]
                    });
                    ++m_nextSpawnPoint;
                }
            }

            if (UpdateEnemies(
                deltaTime,
                m_waves.GetEnemySpeedMultiplier()
            ))
            {
                m_gameManager.LoseGame();
                currentState = m_gameManager.GetCurrentStateType();
            }
        }

        if (stateBeforeMouse == GameStateType::Playing &&
            currentState == GameStateType::Playing &&
            input.windowActive && input.leftButtonPressed)
        {
            if (Shoot())
            {
                m_gameManager.AddScore(100U);
                m_feedback.SetText("TOUCHE +100");
                m_feedback.SetColor({0.0F, 1.0F, 0.4F, 1.0F});

                if (m_waves.GetCurrentWave() >= 3U &&
                    m_waves.IsWaveComplete(
                        static_cast<std::uint32_t>(m_enemies.size())
                    ))
                {
                    m_gameManager.WinGame();
                    currentState = m_gameManager.GetCurrentStateType();
                }
            }
            else
            {
                m_feedback.SetText("RATE");
                m_feedback.SetColor({1.0F, 0.25F, 0.2F, 1.0F});
            }

            m_feedback.SetVisible(true);
            m_feedbackTimer = 0.6F;
        }

        if (m_feedbackTimer > 0.0F)
        {
            m_feedbackTimer -= deltaTime;
            if (m_feedbackTimer <= 0.0F)
                m_feedback.SetVisible(false);
        }

        m_status.SetText(
            "VAGUE " + std::to_string(m_waves.GetCurrentWave()) +
            "  ENNEMIS " + std::to_string(m_enemies.size())
        );

        m_previousState = m_gameManager.GetCurrentStateType();
    }

    void TronGame::RenderUI(IUIRenderer& renderer) const
    {
        m_gameManager.Render(renderer);

        if (m_gameManager.GetCurrentStateType() == GameStateType::Playing)
        {
            m_status.Render(renderer);
            m_hint.Render(renderer);
            m_feedback.Render(renderer);
        }
    }

    bool TronGame::IsRunning() const noexcept
    {
        return m_gameManager.IsRunning();
    }

    GameStateType TronGame::GetCurrentStateType() const noexcept
    {
        return m_gameManager.GetCurrentStateType();
    }

    const LevelGenerator& TronGame::GetLevel() const noexcept
    {
        return m_level;
    }

    const std::vector<Enemy>& TronGame::GetEnemies() const noexcept
    {
        return m_enemies;
    }

    LevelPoint TronGame::GetCameraPosition() const noexcept
    {
        return m_cameraPosition;
    }

    float TronGame::GetCameraYaw() const noexcept
    {
        return m_cameraYaw;
    }

    float TronGame::GetCameraPitch() const noexcept
    {
        return m_cameraPitch;
    }

    void TronGame::ResetGameplay(const bool resetScore)
    {
        const auto seed = static_cast<std::uint32_t>(
            std::chrono::steady_clock::now().time_since_epoch().count()
        );
        m_level.Generate(seed, 8U, 45.0F);
        m_waves.Start();
        m_enemies.clear();
        m_nextSpawnPoint = 0;
        m_cameraPosition = {0.0F, 1.0F, -5.0F};
        m_cameraYaw = 0.0F;
        m_cameraPitch = 0.0F;

        if (resetScore)
            m_gameManager.ResetGame();

        m_feedback.SetVisible(false);
        m_feedbackTimer = 0.0F;
    }

    void TronGame::UpdateCamera(
        const float deltaTime,
        const GameInput& input
    )
    {
        m_cameraYaw += input.mouseDeltaX * 0.0025F;
        m_cameraPitch -= input.mouseDeltaY * 0.0025F;
        m_cameraPitch = std::clamp(m_cameraPitch, -1.4F, 1.4F);

        const float movement = 8.0F * deltaTime;
        const LevelPoint forward {
            std::sinf(m_cameraYaw),
            0.0F,
            std::cosf(m_cameraYaw)
        };
        const LevelPoint right {
            std::cosf(m_cameraYaw),
            0.0F,
            -std::sinf(m_cameraYaw)
        };

        if (input.moveForward)
        {
            m_cameraPosition.x += forward.x * movement;
            m_cameraPosition.z += forward.z * movement;
        }
        if (input.moveBackward)
        {
            m_cameraPosition.x -= forward.x * movement;
            m_cameraPosition.z -= forward.z * movement;
        }
        if (input.moveRight)
        {
            m_cameraPosition.x += right.x * movement;
            m_cameraPosition.z += right.z * movement;
        }
        if (input.moveLeft)
        {
            m_cameraPosition.x -= right.x * movement;
            m_cameraPosition.z -= right.z * movement;
        }
    }

    bool TronGame::Shoot()
    {
        const LevelPoint direction {
            std::sinf(m_cameraYaw) * std::cosf(m_cameraPitch),
            std::sinf(m_cameraPitch),
            std::cosf(m_cameraYaw) * std::cosf(m_cameraPitch)
        };

        float closestObstacle = std::numeric_limits<float>::max();
        for (const LevelObstacle& obstacle : m_level.GetObstacles())
        {
            const LevelPoint halfSize {
                obstacle.size.x * 0.2F,
                obstacle.size.y * 0.2F,
                obstacle.size.z * 0.2F
            };
            float distance = 0.0F;
            if (RayIntersectsBox(
                m_cameraPosition,
                direction,
                {
                    obstacle.position.x - halfSize.x,
                    obstacle.position.y - halfSize.y,
                    obstacle.position.z - halfSize.z
                },
                {
                    obstacle.position.x + halfSize.x,
                    obstacle.position.y + halfSize.y,
                    obstacle.position.z + halfSize.z
                },
                distance
            ))
            {
                closestObstacle = std::min(closestObstacle, distance);
            }
        }

        std::size_t hitEnemy = m_enemies.size();
        float closestEnemy = std::numeric_limits<float>::max();
        for (std::size_t index = 0; index < m_enemies.size(); ++index)
        {
            const LevelPoint& position = m_enemies[index].position;
            float distance = 0.0F;
            if (RayIntersectsBox(
                m_cameraPosition,
                direction,
                {position.x - 0.5F, position.y - 0.5F, position.z - 0.5F},
                {position.x + 0.5F, position.y + 0.5F, position.z + 0.5F},
                distance
            ) && distance < closestEnemy)
            {
                closestEnemy = distance;
                hitEnemy = index;
            }
        }

        if (hitEnemy == m_enemies.size() || closestObstacle < closestEnemy)
            return false;

        m_enemies.erase(
            m_enemies.begin() + static_cast<std::ptrdiff_t>(hitEnemy)
        );
        return true;
    }

    bool TronGame::UpdateEnemies(
        const float deltaTime,
        const float speedMultiplier
    )
    {
        const float speed = 1.5F * speedMultiplier;

        for (Enemy& enemy : m_enemies)
        {
            const float x = m_cameraPosition.x - enemy.position.x;
            const float y = m_cameraPosition.y - enemy.position.y;
            const float z = m_cameraPosition.z - enemy.position.z;
            const float distance = std::sqrt(x * x + y * y + z * z);

            if (distance <= 1.25F)
                return true;

            const float movement = speed * deltaTime / distance;
            enemy.position.x += x * movement;
            enemy.position.y += y * movement;
            enemy.position.z += z * movement;
        }

        return false;
    }

    bool TronGame::RayIntersectsBox(
        const LevelPoint origin,
        const LevelPoint direction,
        const LevelPoint minimum,
        const LevelPoint maximum,
        float& distance
    )
    {
        const float origins[] = {origin.x, origin.y, origin.z};
        const float directions[] = {direction.x, direction.y, direction.z};
        const float minimums[] = {minimum.x, minimum.y, minimum.z};
        const float maximums[] = {maximum.x, maximum.y, maximum.z};
        float minimumDistance = 0.0F;
        float maximumDistance = std::numeric_limits<float>::max();

        for (int axis = 0; axis < 3; ++axis)
        {
            if (std::abs(directions[axis]) < 0.0001F)
            {
                if (origins[axis] < minimums[axis] ||
                    origins[axis] > maximums[axis])
                    return false;
                continue;
            }

            float nearDistance =
                (minimums[axis] - origins[axis]) / directions[axis];
            float farDistance =
                (maximums[axis] - origins[axis]) / directions[axis];
            if (nearDistance > farDistance)
                std::swap(nearDistance, farDistance);

            minimumDistance = std::max(minimumDistance, nearDistance);
            maximumDistance = std::min(maximumDistance, farDistance);
            if (minimumDistance > maximumDistance)
                return false;
        }

        distance = minimumDistance;
        return maximumDistance >= 0.0F;
    }
}
