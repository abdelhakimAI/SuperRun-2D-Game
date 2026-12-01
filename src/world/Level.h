#pragma once

#include "Background.h"
#include "LevelData.h"

#include "../entities/GameObject.h"

#include <SFML/Graphics.hpp>

#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

class Level
{
public:
    Level();

    void load(int levelId, const std::unordered_set<std::string>& collectedCoinIds);
    void update(float deltaSeconds, float worldSpeed);
    void draw(sf::RenderTarget& target) const;
    void resetAfterDeath(const std::unordered_set<std::string>& collectedCoinIds);

    int getLevelId() const noexcept;
    const std::string& getName() const noexcept;
    sf::Vector2f getSpawnPoint() const noexcept;
    float getScrollOffset() const noexcept;
    float getLevelBottom() const noexcept;
    float getWorldWidth() const noexcept;
    std::vector<std::unique_ptr<GameObject>>& getObjects() noexcept;
    const std::vector<std::unique_ptr<GameObject>>& getObjects() const noexcept;

private:
    void createObjects(const std::unordered_set<std::string>& collectedCoinIds);

    LevelData data_;
    Background background_;
    std::vector<std::unique_ptr<GameObject>> objects_;
    float scrollOffset_{0.0F};
};
