#pragma once

#include "Level.h"

#include <string>
#include <unordered_set>

class LevelManager
{
public:
    LevelManager() = default;

    void loadLevel(int levelId, const std::unordered_set<std::string>& collectedCoinIds);
    void resetCurrentLevel(const std::unordered_set<std::string>& collectedCoinIds);
    void update(float deltaSeconds, float worldSpeed);
    void draw(sf::RenderTarget& target) const;

    Level& getCurrentLevel() noexcept;
    const Level& getCurrentLevel() const noexcept;

private:
    Level currentLevel_;
};
