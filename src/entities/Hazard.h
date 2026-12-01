#pragma once

#include "GameObject.h"

class Hazard : public GameObject
{
public:
    Hazard(std::string id, sf::FloatRect bounds);

    void draw(sf::RenderTarget& target, float scrollOffset) const override;
};
