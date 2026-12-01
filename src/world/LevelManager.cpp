#include "LevelManager.h"

void LevelManager::loadLevel(
    int levelId,
    const std::unordered_set<std::string>& collectedCoinIds)
{
    currentLevel_.load(levelId, collectedCoinIds);
}

void LevelManager::resetCurrentLevel(
    const std::unordered_set<std::string>& collectedCoinIds)
{
    currentLevel_.resetAfterDeath(collectedCoinIds);
}

void LevelManager::update(float deltaSeconds, float worldSpeed)
{
    currentLevel_.update(deltaSeconds, worldSpeed);
}

void LevelManager::draw(sf::RenderTarget& target) const
{
    currentLevel_.draw(target);
}

Level& LevelManager::getCurrentLevel() noexcept
{
    return currentLevel_;
}

const Level& LevelManager::getCurrentLevel() const noexcept
{
    return currentLevel_;
}
