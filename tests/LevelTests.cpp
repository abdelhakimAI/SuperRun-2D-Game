#include "world/Level.h"
#include "world/LevelData.h"
#include "world/LevelManager.h"

#include "entities/Coin.h"
#include "entities/Enemy.h"

#include <cassert>
#include <string>
#include <unordered_set>

int main()
{
    const LevelData paris = LevelData::create(1);
    const LevelData desert = LevelData::create(2);
    const LevelData fuji = LevelData::create(3);

    assert(paris.name == "Paris Run");
    assert(paris.country == "France");
    assert(paris.landmark == "Eiffel Tower");
    assert(desert.name == "Desert Dash");
    assert(desert.country == "Egypt");
    assert(desert.landmark == "Giza Pyramids");
    assert(fuji.name == "Fuji Finale");
    assert(fuji.country == "Japan");
    assert(fuji.landmark == "Mount Fuji");
    assert(paris.worldWidth > 4500.0F);
    assert(paris.objects.size() >= 15);
    assert(desert.objects.size() == paris.objects.size());
    assert(fuji.objects.size() == paris.objects.size());

    Level level;
    level.load(1, {});
    assert(level.getLevelId() == 1);
    assert(level.getName() == "Paris Run");
    assert(level.getScrollOffset() == 0.0F);

    level.update(0.5F, 200.0F);
    assert(level.getScrollOffset() > 99.0F);
    assert(level.getScrollOffset() < 101.0F);

    bool foundCoin = false;
    bool foundEnemy = false;
    for (const auto& object : level.getObjects())
    {
        if (object->getId() == "L1_COIN_01")
            foundCoin = true;
        if (object->getId() == "L1_ENEMY_01")
            foundEnemy = true;
    }
    assert(foundCoin);
    assert(foundEnemy);

    // Death resets the scroll and enemies but keeps run-wide coin IDs collected.
    level.resetAfterDeath(std::unordered_set<std::string>{"L1_COIN_01"});
    assert(level.getScrollOffset() == 0.0F);
    for (const auto& object : level.getObjects())
    {
        if (object->getId() == "L1_COIN_01")
            assert(!object->isActive());
        if (object->getId() == "L1_ENEMY_01")
            assert(object->isActive());
    }

    LevelManager manager;
    manager.loadLevel(2, {});
    assert(manager.getCurrentLevel().getLevelId() == 2);
    manager.loadLevel(3, {});
    assert(manager.getCurrentLevel().getName() == "Fuji Finale");
    return 0;
}
