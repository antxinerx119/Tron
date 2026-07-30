#include "../HPP/LevelGenerator.hpp"

#include <algorithm>
#include <random>

namespace Tron
{
    void LevelGenerator::Generate(
        const std::uint32_t seed,
        const std::uint32_t obstacleCount,
        const float levelLength
    )
    {
        m_obstacles.clear();
        m_enemySpawnPoints.clear();

        std::mt19937 generator(seed);
        std::uniform_real_distribution<float> xDistribution(-18.0F, 18.0F);
        std::uniform_real_distribution<float> yDistribution(-8.0F, 8.0F);
        std::uniform_real_distribution<float> zDistribution(
            20.0F,
            std::max(21.0F, levelLength)
        );
        std::uniform_real_distribution<float> sizeDistribution(1.5F, 5.0F);

        m_obstacles.reserve(obstacleCount);

        for (std::uint32_t index = 0; index < obstacleCount; ++index)
        {
            LevelObstacle obstacle;
            obstacle.position = {
                xDistribution(generator),
                yDistribution(generator),
                zDistribution(generator)
            };

            const float size = sizeDistribution(generator);
            obstacle.size = {size, size, size};

            m_obstacles.push_back(obstacle);
        }

        constexpr std::uint32_t spawnPointCount = 12U;
        m_enemySpawnPoints.reserve(spawnPointCount);

        for (std::uint32_t index = 0; index < spawnPointCount; ++index)
        {
            m_enemySpawnPoints.push_back({
                xDistribution(generator),
                yDistribution(generator),
                zDistribution(generator)
            });
        }
    }

    const std::vector<LevelObstacle>&
    LevelGenerator::GetObstacles() const noexcept
    {
        return m_obstacles;
    }

    const std::vector<LevelPoint>&
    LevelGenerator::GetEnemySpawnPoints() const noexcept
    {
        return m_enemySpawnPoints;
    }
}
