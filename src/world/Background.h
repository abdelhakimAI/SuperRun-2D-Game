#pragma once

#include <SFML/Graphics.hpp>

class Background
{
public:
    // Background landmarks are decorative only and never enter collision data.
    void draw(sf::RenderTarget& target, float scrollOffset, int levelId) const;
};
