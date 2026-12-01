#pragma once

#include "GameObject.h"

class LowObstacle : public GameObject
{
public:
    LowObstacle(std::string id, sf::FloatRect bounds);

    void draw(sf::RenderTarget& target, float scrollOffset) const override;
};
