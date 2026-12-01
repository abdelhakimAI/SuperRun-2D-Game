#include "LevelData.h"

#include <algorithm>
#include <string>

namespace
{
void addObject(LevelData& data,
               ObjectType type,
               const std::string& id,
               sf::FloatRect bounds,
               float patrolLeft = 0.0F,
               float patrolRight = 0.0F,
               float patrolSpeed = 0.0F)
{
    data.objects.push_back({
        type, id, bounds, patrolLeft, patrolRight, patrolSpeed
    });
}

void addCoursePlatforms(LevelData& data, const std::string& prefix)
{
    addObject(data, ObjectType::Platform, prefix + "_PLATFORM_01",
              {{0.0F, 620.0F}, {1320.0F, 230.0F}});
    addObject(data, ObjectType::Platform, prefix + "_PLATFORM_02",
              {{1550.0F, 620.0F}, {1200.0F, 230.0F}});
    addObject(data, ObjectType::Platform, prefix + "_PLATFORM_03",
              {{2950.0F, 620.0F}, {1060.0F, 230.0F}});
    addObject(data, ObjectType::Platform, prefix + "_PLATFORM_04",
              {{4240.0F, 620.0F}, {760.0F, 230.0F}});
}

void addParisCourse(LevelData& data)
{
    const std::string prefix = "L1";
    addCoursePlatforms(data, prefix);
    addObject(data, ObjectType::Coin, "L1_COIN_01", {{440.0F, 565.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L1_COIN_02", {{850.0F, 500.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L1_COIN_03", {{1450.0F, 505.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L1_COIN_04", {{1850.0F, 565.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L1_COIN_05", {{2500.0F, 500.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L1_COIN_06", {{3320.0F, 565.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L1_COIN_07", {{4040.0F, 500.0F}, {22.0F, 22.0F}});

    addObject(data, ObjectType::Enemy, "L1_ENEMY_01",
              {{760.0F, 558.0F}, {54.0F, 62.0F}}, 710.0F, 900.0F, 55.0F);
    addObject(data, ObjectType::Enemy, "L1_ENEMY_02",
              {{2050.0F, 558.0F}, {54.0F, 62.0F}}, 1980.0F, 2200.0F, 65.0F);
    addObject(data, ObjectType::Enemy, "L1_ENEMY_03",
              {{3480.0F, 558.0F}, {54.0F, 62.0F}}, 3400.0F, 3620.0F, 70.0F);

    addObject(data, ObjectType::Hazard, "L1_SPIKES_01",
              {{1150.0F, 590.0F}, {64.0F, 30.0F}});
    addObject(data, ObjectType::Hazard, "L1_SPIKES_02",
              {{2380.0F, 590.0F}, {64.0F, 30.0F}});
    addObject(data, ObjectType::Hazard, "L1_SPIKES_03",
              {{3730.0F, 590.0F}, {64.0F, 30.0F}});

    addObject(data, ObjectType::LowObstacle, "L1_LOW_01",
              {{540.0F, 520.0F}, {72.0F, 60.0F}});
    addObject(data, ObjectType::LowObstacle, "L1_LOW_02",
              {{1800.0F, 520.0F}, {72.0F, 60.0F}});
    addObject(data, ObjectType::LowObstacle, "L1_LOW_03",
              {{3190.0F, 520.0F}, {72.0F, 60.0F}});

    addObject(data, ObjectType::Exit, "L1_EXIT",
              {{4890.0F, 465.0F}, {64.0F, 155.0F}});
}

void addDesertCourse(LevelData& data)
{
    const std::string prefix = "L2";
    addCoursePlatforms(data, prefix);
    addObject(data, ObjectType::Coin, "L2_COIN_01", {{520.0F, 565.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L2_COIN_02", {{930.0F, 500.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L2_COIN_03", {{1430.0F, 505.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L2_COIN_04", {{1960.0F, 565.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L2_COIN_05", {{2700.0F, 500.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L2_COIN_06", {{3440.0F, 565.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L2_COIN_07", {{4070.0F, 500.0F}, {22.0F, 22.0F}});

    addObject(data, ObjectType::Enemy, "L2_ENEMY_01",
              {{830.0F, 558.0F}, {54.0F, 62.0F}}, 770.0F, 950.0F, 60.0F);
    addObject(data, ObjectType::Enemy, "L2_ENEMY_02",
              {{2180.0F, 558.0F}, {54.0F, 62.0F}}, 2100.0F, 2320.0F, 75.0F);
    addObject(data, ObjectType::Enemy, "L2_ENEMY_03",
              {{3540.0F, 558.0F}, {54.0F, 62.0F}}, 3460.0F, 3670.0F, 80.0F);

    addObject(data, ObjectType::Hazard, "L2_SPIKES_01",
              {{1220.0F, 590.0F}, {64.0F, 30.0F}});
    addObject(data, ObjectType::Hazard, "L2_SPIKES_02",
              {{2440.0F, 590.0F}, {64.0F, 30.0F}});
    addObject(data, ObjectType::Hazard, "L2_SPIKES_03",
              {{3800.0F, 590.0F}, {64.0F, 30.0F}});

    addObject(data, ObjectType::LowObstacle, "L2_LOW_01",
              {{620.0F, 520.0F}, {72.0F, 60.0F}});
    addObject(data, ObjectType::LowObstacle, "L2_LOW_02",
              {{1890.0F, 520.0F}, {72.0F, 60.0F}});
    addObject(data, ObjectType::LowObstacle, "L2_LOW_03",
              {{3260.0F, 520.0F}, {72.0F, 60.0F}});

    addObject(data, ObjectType::Exit, "L2_EXIT",
              {{4890.0F, 465.0F}, {64.0F, 155.0F}});
}

void addFujiCourse(LevelData& data)
{
    const std::string prefix = "L3";
    addCoursePlatforms(data, prefix);
    addObject(data, ObjectType::Coin, "L3_COIN_01", {{470.0F, 565.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L3_COIN_02", {{990.0F, 500.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L3_COIN_03", {{1430.0F, 505.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L3_COIN_04", {{1930.0F, 565.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L3_COIN_05", {{2590.0F, 500.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L3_COIN_06", {{3380.0F, 565.0F}, {22.0F, 22.0F}});
    addObject(data, ObjectType::Coin, "L3_COIN_07", {{4090.0F, 500.0F}, {22.0F, 22.0F}});

    addObject(data, ObjectType::Enemy, "L3_ENEMY_01",
              {{780.0F, 558.0F}, {54.0F, 62.0F}}, 720.0F, 920.0F, 65.0F);
    addObject(data, ObjectType::Enemy, "L3_ENEMY_02",
              {{2130.0F, 558.0F}, {54.0F, 62.0F}}, 2050.0F, 2280.0F, 80.0F);
    addObject(data, ObjectType::Enemy, "L3_ENEMY_03",
              {{3550.0F, 558.0F}, {54.0F, 62.0F}}, 3470.0F, 3690.0F, 85.0F);

    addObject(data, ObjectType::Hazard, "L3_SPIKES_01",
              {{1160.0F, 590.0F}, {64.0F, 30.0F}});
    addObject(data, ObjectType::Hazard, "L3_SPIKES_02",
              {{2420.0F, 590.0F}, {64.0F, 30.0F}});
    addObject(data, ObjectType::Hazard, "L3_SPIKES_03",
              {{3760.0F, 590.0F}, {64.0F, 30.0F}});

    addObject(data, ObjectType::LowObstacle, "L3_LOW_01",
              {{560.0F, 520.0F}, {72.0F, 60.0F}});
    addObject(data, ObjectType::LowObstacle, "L3_LOW_02",
              {{1810.0F, 520.0F}, {72.0F, 60.0F}});
    addObject(data, ObjectType::LowObstacle, "L3_LOW_03",
              {{3240.0F, 520.0F}, {72.0F, 60.0F}});

    addObject(data, ObjectType::Exit, "L3_EXIT",
              {{4890.0F, 465.0F}, {64.0F, 155.0F}});
}
}

LevelData LevelData::create(int requestedLevelId)
{
    LevelData data;
    data.levelId = std::clamp(requestedLevelId, 1, 3);
    data.worldWidth = 5000.0F;
    data.levelBottom = 850.0F;
    data.spawnPoint = {220.0F, 558.0F};

    switch (data.levelId)
    {
        case 1:
            data.name = "Paris Run";
            data.country = "France";
            data.landmark = "Eiffel Tower";
            addParisCourse(data);
            break;

        case 2:
            data.name = "Desert Dash";
            data.country = "Egypt";
            data.landmark = "Giza Pyramids";
            addDesertCourse(data);
            break;

        case 3:
        default:
            data.name = "Fuji Finale";
            data.country = "Japan";
            data.landmark = "Mount Fuji";
            addFujiCourse(data);
            break;
    }

    return data;
}
