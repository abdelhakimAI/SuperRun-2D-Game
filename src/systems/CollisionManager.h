#pragma once

#include "CollisionEvent.h"

#include "../entities/GameObject.h"
#include "../player/Player.h"

#include <memory>
#include <vector>

class CollisionManager
{
public:
    // Player bounds are screen-space. Object bounds are world-space and are
    // translated once using the Level's shared scroll offset.
    std::vector<CollisionEvent> checkPlayerCollisions(
        Player& player,
        std::vector<std::unique_ptr<GameObject>>& objects,
        float scrollOffset,
        float levelBottom
    ) const;
};
