#pragma once

#include "GameObject.h"

class Exit : public GameObject
{
public:
    Exit(std::string id, sf::FloatRect bounds);

    void draw(sf::RenderTarget& target, float scrollOffset) const override;
};
