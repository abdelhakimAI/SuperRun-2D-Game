#include "Enemy.h"

#include <algorithm>
#include <cmath>
#include <utility>

Enemy::Enemy(std::string id,
             sf::FloatRect bounds,
             float patrolLeft,
             float patrolRight,
             float patrolSpeed)
    : GameObject(std::move(id), ObjectType::Enemy, bounds),
      patrolLeft_(std::min(patrolLeft, patrolRight)),
      patrolRight_(std::max(patrolLeft, patrolRight)),
      patrolSpeed_(std::max(0.0F, patrolSpeed))
{
}

void Enemy::update(float deltaSeconds)
{
    if (!active_ || defeated_ || !std::isfinite(deltaSeconds) || deltaSeconds <= 0.0F)
        return;

    float nextX = bounds_.position.x + direction_ * patrolSpeed_ * deltaSeconds;
    if (nextX < patrolLeft_)
    {
        nextX = patrolLeft_;
        direction_ = 1.0F;
    }
    else if (nextX + bounds_.size.x > patrolRight_)
    {
        nextX = patrolRight_ - bounds_.size.x;
        direction_ = -1.0F;
    }

    bounds_.position.x = nextX;
}

void Enemy::draw(sf::RenderTarget& target, float scrollOffset) const
{
    if (!active_ || defeated_)
        return;

    const sf::FloatRect screen = getScreenBounds(scrollOffset);
    sf::RectangleShape body(screen.size);
    body.setPosition(screen.position);
    body.setFillColor(sf::Color(220, 104, 92));
    body.setOutlineThickness(2.0F);
    body.setOutlineColor(sf::Color(75, 36, 46));
    target.draw(body);

    sf::CircleShape eye(3.0F);
    eye.setFillColor(sf::Color::White);
    eye.setPosition({screen.position.x + screen.size.x * 0.65F,
                     screen.position.y + 12.0F});
    target.draw(eye);
}

bool Enemy::defeat() noexcept
{
    if (defeated_ || !active_)
        return false;

    defeated_ = true;
    active_ = false;
    return true;
}

bool Enemy::isDefeated() const noexcept
{
    return defeated_;
}

void Enemy::reset()
{
    GameObject::reset();
    defeated_ = false;
    direction_ = 1.0F;
}
