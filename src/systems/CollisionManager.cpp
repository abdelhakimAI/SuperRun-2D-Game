#include "CollisionManager.h"

#include "../entities/Coin.h"
#include "../entities/Enemy.h"
#include "../entities/Exit.h"
#include "../entities/Hazard.h"
#include "../entities/LowObstacle.h"
#include "../entities/Platform.h"

#include <cmath>

namespace
{
bool overlaps(const sf::FloatRect& first, const sf::FloatRect& second)
{
    return first.position.x < second.position.x + second.size.x &&
           first.position.x + first.size.x > second.position.x &&
           first.position.y < second.position.y + second.size.y &&
           first.position.y + first.size.y > second.position.y;
}

bool horizontalOverlap(const sf::FloatRect& first, const sf::FloatRect& second)
{
    return first.position.x < second.position.x + second.size.x &&
           first.position.x + first.size.x > second.position.x;
}
}

std::vector<CollisionEvent> CollisionManager::checkPlayerCollisions(
    Player& player,
    std::vector<std::unique_ptr<GameObject>>& objects,
    float scrollOffset,
    float levelBottom
) const
{
    std::vector<CollisionEvent> events;
    const sf::FloatRect previousPlayerBounds = player.getPreviousBounds();
    sf::FloatRect playerBounds = player.getBounds();

    // Resolve platform landings/support before checking damaging objects.
    bool hasGroundSupport = false;
    for (const auto& object : objects)
    {
        if (!object || !object->isActive() || object->getType() != ObjectType::Platform)
            continue;

        const auto* platform = dynamic_cast<const Platform*>(object.get());
        if (platform == nullptr || !platform->isSolid())
            continue;

        const sf::FloatRect platformBounds = platform->getScreenBounds(scrollOffset);
        if (!horizontalOverlap(playerBounds, platformBounds))
            continue;

        const float platformTop = platformBounds.position.y;
        const float previousBottom = previousPlayerBounds.position.y + previousPlayerBounds.size.y;
        const float playerBottom = playerBounds.position.y + playerBounds.size.y;

        const bool crossedPlatformTop =
            player.isDescending() &&
            previousBottom <= platformTop + 4.0F &&
            playerBottom >= platformTop;

        const bool restingOnPlatform =
            player.isGrounded() &&
            std::abs(playerBottom - platformTop) <= 3.0F;

        if (crossedPlatformTop || restingOnPlatform)
        {
            player.landOn(platformTop);
            playerBounds = player.getBounds();
            hasGroundSupport = true;
            break;
        }
    }

    if (player.isGrounded() && !hasGroundSupport)
        player.releaseGround();

    bool damageReported = false;
    const auto reportDamage = [&](const std::string& objectId)
    {
        if (!damageReported && !player.isProtected())
        {
            events.push_back({CollisionEventType::PlayerDamaged, objectId, 0});
            damageReported = true;
        }
    };

    for (const auto& object : objects)
    {
        if (!object || !object->isActive())
            continue;

        const sf::FloatRect objectBounds = object->getScreenBounds(scrollOffset);
        playerBounds = player.getBounds();

        if (!overlaps(playerBounds, objectBounds))
            continue;

        switch (object->getType())
        {
            case ObjectType::Platform:
                break;

            case ObjectType::Coin:
            {
                auto* coin = dynamic_cast<Coin*>(object.get());
                if (coin != nullptr && coin->collect())
                {
                    events.push_back({
                        CollisionEventType::CoinCollected,
                        coin->getId(),
                        coin->getValue()
                    });
                }
                break;
            }

            case ObjectType::Enemy:
            {
                auto* enemy = dynamic_cast<Enemy*>(object.get());
                if (enemy == nullptr)
                    break;

                const float previousBottom =
                    previousPlayerBounds.position.y + previousPlayerBounds.size.y;
                const float currentBottom =
                    playerBounds.position.y + playerBounds.size.y;
                const float enemyTop = objectBounds.position.y;

                const bool stompFromAbove =
                    player.isDescending() &&
                    previousBottom <= enemyTop + 10.0F &&
                    currentBottom <= enemyTop + objectBounds.size.y * 0.72F;

                if (stompFromAbove && enemy->defeat())
                {
                    player.stompBounce();
                    events.push_back({CollisionEventType::EnemyStomped, enemy->getId(), 0});
                }
                else
                {
                    reportDamage(enemy->getId());
                }
                break;
            }

            case ObjectType::Hazard:
                reportDamage(object->getId());
                break;

            case ObjectType::LowObstacle:
                if (!player.isSliding())
                    reportDamage(object->getId());
                break;

            case ObjectType::Exit:
                events.push_back({CollisionEventType::ExitReached, object->getId(), 0});
                object->setActive(false);
                break;
        }
    }

    if (player.getBounds().position.y > levelBottom)
        reportDamage("PIT");

    return events;
}
