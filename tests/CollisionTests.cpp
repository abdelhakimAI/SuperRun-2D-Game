#include "entities/Coin.h"
#include "entities/Enemy.h"
#include "entities/Exit.h"
#include "entities/Hazard.h"
#include "entities/LowObstacle.h"
#include "entities/Platform.h"
#include "player/Player.h"
#include "systems/CollisionManager.h"

#include <cassert>
#include <memory>
#include <vector>

namespace
{
bool contains(const std::vector<CollisionEvent>& events, CollisionEventType type)
{
    for (const auto& event : events)
    {
        if (event.type == type)
            return true;
    }
    return false;
}

GameConfig testConfig()
{
    GameConfig config;
    config.gravity = 1600.0F;
    config.jumpVelocity = 620.0F;
    config.slideDuration = 0.6F;
    config.protectionDuration = 1.0F;
    return config;
}
}

int main()
{
    CollisionManager collisions;
    const GameConfig config = testConfig();

    // A standing player is supported by a solid platform in world coordinates.
    {
        Player player({220.0F, 558.0F});
        std::vector<std::unique_ptr<GameObject>> objects;
        objects.push_back(std::make_unique<Platform>(
            "L1_PLATFORM_01", sf::FloatRect({0.0F, 620.0F}, {900.0F, 180.0F})));
        collisions.checkPlayerCollisions(player, objects, 0.0F, 800.0F);
        assert(player.isGrounded());
    }

    // A coin produces one event only and becomes inactive.
    {
        Player player({220.0F, 558.0F});
        std::vector<std::unique_ptr<GameObject>> objects;
        auto coin = std::make_unique<Coin>(
            "L1_COIN_01", sf::FloatRect({230.0F, 540.0F}, {22.0F, 22.0F}));
        Coin* coinPointer = coin.get();
        objects.push_back(std::move(coin));

        const auto first = collisions.checkPlayerCollisions(player, objects, 0.0F, 800.0F);
        assert(contains(first, CollisionEventType::CoinCollected));
        assert(!coinPointer->isActive());

        const auto second = collisions.checkPlayerCollisions(player, objects, 0.0F, 800.0F);
        assert(!contains(second, CollisionEventType::CoinCollected));
    }

    // A descending contact against the upper part of an enemy is a stomp.
    {
        Player player({220.0F, 480.0F});
        player.releaseGround();
        player.update(0.17F, InputState{}, config);

        std::vector<std::unique_ptr<GameObject>> objects;
        auto enemy = std::make_unique<Enemy>(
            "L1_ENEMY_01",
            sf::FloatRect({220.0F, 580.0F}, {54.0F, 62.0F}),
            180.0F, 400.0F, 50.0F);
        Enemy* enemyPointer = enemy.get();
        objects.push_back(std::move(enemy));

        const auto events = collisions.checkPlayerCollisions(player, objects, 0.0F, 800.0F);
        assert(contains(events, CollisionEventType::EnemyStomped));
        assert(enemyPointer->isDefeated());
        assert(!player.isDescending());
    }

    // A side contact with a live enemy damages the player.
    {
        Player player({220.0F, 558.0F});
        std::vector<std::unique_ptr<GameObject>> objects;
        objects.push_back(std::make_unique<Enemy>(
            "L1_ENEMY_02",
            sf::FloatRect({250.0F, 558.0F}, {54.0F, 62.0F}),
            220.0F, 360.0F, 40.0F));
        const auto events = collisions.checkPlayerCollisions(player, objects, 0.0F, 800.0F);
        assert(contains(events, CollisionEventType::PlayerDamaged));
    }

    // Hazards and non-slide low obstacles damage; sliding clears the overhead object.
    {
        Player player({220.0F, 558.0F});
        std::vector<std::unique_ptr<GameObject>> hazards;
        hazards.push_back(std::make_unique<Hazard>(
            "L1_SPIKES_01",
            sf::FloatRect({220.0F, 590.0F}, {54.0F, 30.0F})));
        assert(contains(
            collisions.checkPlayerCollisions(player, hazards, 0.0F, 800.0F),
            CollisionEventType::PlayerDamaged));

        Player standing({220.0F, 558.0F});
        std::vector<std::unique_ptr<GameObject>> overhead;
        overhead.push_back(std::make_unique<LowObstacle>(
            "L1_LOW_01",
            sf::FloatRect({220.0F, 520.0F}, {54.0F, 60.0F})));
        assert(contains(
            collisions.checkPlayerCollisions(standing, overhead, 0.0F, 800.0F),
            CollisionEventType::PlayerDamaged));

        Player sliding({220.0F, 558.0F});
        InputState slide;
        slide.slidePressed = true;
        sliding.update(0.016F, slide, config);
        const auto slideEvents = collisions.checkPlayerCollisions(
            sliding, overhead, 0.0F, 800.0F);
        assert(!contains(slideEvents, CollisionEventType::PlayerDamaged));
        assert(sliding.isSliding());
    }

    // World-to-screen translation uses the supplied scroll offset exactly once.
    {
        Player player({220.0F, 558.0F});
        std::vector<std::unique_ptr<GameObject>> objects;
        objects.push_back(std::make_unique<Coin>(
            "L2_COIN_SCROLL",
            sf::FloatRect({520.0F, 540.0F}, {22.0F, 22.0F})));
        const auto events = collisions.checkPlayerCollisions(player, objects, 300.0F, 800.0F);
        assert(contains(events, CollisionEventType::CoinCollected));
    }

    // Reaching a level exit emits one progression event and disables the trigger.
    {
        Player player({220.0F, 558.0F});
        std::vector<std::unique_ptr<GameObject>> objects;
        auto exit = std::make_unique<Exit>(
            "L1_EXIT", sf::FloatRect({220.0F, 550.0F}, {64.0F, 70.0F}));
        Exit* exitPointer = exit.get();
        objects.push_back(std::move(exit));

        const auto events = collisions.checkPlayerCollisions(player, objects, 0.0F, 800.0F);
        assert(contains(events, CollisionEventType::ExitReached));
        assert(!exitPointer->isActive());
    }

    // Falling below the finite level boundary emits one damage event.
    {
        Player player({220.0F, 825.0F});
        player.releaseGround();
        std::vector<std::unique_ptr<GameObject>> objects;
        const auto events = collisions.checkPlayerCollisions(player, objects, 0.0F, 800.0F);
        assert(contains(events, CollisionEventType::PlayerDamaged));
    }

    return 0;
}
