#pragma once

#include "../entities/GameObject.h"

#include <SFML/System/Vector2.hpp>

#include <string>
#include <vector>

struct LevelObjectData
{
    ObjectType type{ObjectType::Platform};
    std::string id;
    sf::FloatRect bounds{};
    float patrolLeft{0.0F};
    float patrolRight{0.0F};
    float patrolSpeed{0.0F};
};

struct LevelData
{
    int levelId{1};
    std::string name;
    std::string country;
    std::string landmark;
    float worldWidth{5000.0F};
    float levelBottom{850.0F};
    sf::Vector2f spawnPoint{220.0F, 558.0F};
    std::vector<LevelObjectData> objects;

    static LevelData create(int levelId);
};
