#pragma once

#include <string>

enum class CollisionEventType
{
    CoinCollected,
    EnemyStomped,
    PlayerDamaged,
    ExitReached
};

struct CollisionEvent
{
    CollisionEventType type{CollisionEventType::PlayerDamaged};
    std::string objectId;
    int points{0};
};
