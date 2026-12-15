#include "Level.h"

#include "Visuals.h"

#include "../entities/Coin.h"
#include "../entities/Enemy.h"
#include "../entities/Exit.h"
#include "../entities/Hazard.h"
#include "../entities/LowObstacle.h"
#include "../entities/Platform.h"

#include <algorithm>
#include <cmath>
#include <utility>

Level::Level()
{
    load(1, {});
}

void Level::load(int levelId, const std::unordered_set<std::string>& collectedCoinIds)
{
    data_ = LevelData::create(levelId);
    scrollOffset_ = 0.0F;
    createObjects(collectedCoinIds);
}

void Level::createObjects(const std::unordered_set<std::string>& collectedCoinIds)
{
    objects_.clear();
    objects_.reserve(data_.objects.size());

    for (const auto& item : data_.objects)
    {
        switch (item.type)
        {
            case ObjectType::Platform:
                objects_.push_back(std::make_unique<Platform>(item.id, item.bounds));
                break;

            case ObjectType::Enemy:
                objects_.push_back(std::make_unique<Enemy>(
                    item.id, item.bounds, item.patrolLeft, item.patrolRight, item.patrolSpeed));
                break;

            case ObjectType::Coin:
            {
                auto coin = std::make_unique<Coin>(item.id, item.bounds);
                if (collectedCoinIds.find(item.id) != collectedCoinIds.end())
                    coin->collect();
                objects_.push_back(std::move(coin));
                break;
            }

            case ObjectType::Hazard:
                objects_.push_back(std::make_unique<Hazard>(item.id, item.bounds));
                break;

            case ObjectType::LowObstacle:
                objects_.push_back(std::make_unique<LowObstacle>(item.id, item.bounds));
                break;

            case ObjectType::Exit:
                objects_.push_back(std::make_unique<Exit>(item.id, item.bounds));
                break;
        }
    }
}

void Level::update(float deltaSeconds, float worldSpeed)
{
    if (!std::isfinite(deltaSeconds) || deltaSeconds <= 0.0F)
        return;

    if (std::isfinite(worldSpeed) && worldSpeed > 0.0F)
        scrollOffset_ = std::min(data_.worldWidth, scrollOffset_ + worldSpeed * deltaSeconds);

    for (auto& object : objects_)
    {
        if (object)
            object->update(deltaSeconds);
    }
}

void Level::draw(sf::RenderTarget& target) const
{
    background_.draw(target, scrollOffset_, data_.levelId);

    for (const auto& object : objects_)
    {
        if (object)
            WorldVisuals::drawObject(target, *object, scrollOffset_, data_.levelId);
    }
}

void Level::resetAfterDeath(const std::unordered_set<std::string>& collectedCoinIds)
{
    scrollOffset_ = 0.0F;

    for (auto& object : objects_)
    {
        if (!object)
            continue;

        object->reset();
        if (object->getType() == ObjectType::Coin &&
            collectedCoinIds.find(object->getId()) != collectedCoinIds.end())
        {
            auto* coin = dynamic_cast<Coin*>(object.get());
            if (coin != nullptr)
                coin->collect();
        }
    }
}

int Level::getLevelId() const noexcept
{
    return data_.levelId;
}

const std::string& Level::getName() const noexcept
{
    return data_.name;
}

sf::Vector2f Level::getSpawnPoint() const noexcept
{
    return data_.spawnPoint;
}

float Level::getScrollOffset() const noexcept
{
    return scrollOffset_;
}

float Level::getLevelBottom() const noexcept
{
    return data_.levelBottom;
}

float Level::getWorldWidth() const noexcept
{
    return data_.worldWidth;
}

std::vector<std::unique_ptr<GameObject>>& Level::getObjects() noexcept
{
    return objects_;
}

const std::vector<std::unique_ptr<GameObject>>& Level::getObjects() const noexcept
{
    return objects_;
}

