#pragma once

#include "GameObject.h"

class Enemy : public GameObject
{
public:
    Enemy(std::string id,
          sf::FloatRect bounds,
          float patrolLeft,
          float patrolRight,
          float patrolSpeed);

    void update(float deltaSeconds) override;
    void draw(sf::RenderTarget& target, float scrollOffset) const override;
    bool defeat() noexcept;
    bool isDefeated() const noexcept;
    void reset() override;

private:
    float patrolLeft_{0.0F};
    float patrolRight_{0.0F};
    float patrolSpeed_{70.0F};
    float direction_{1.0F};
    bool defeated_{false};
};
