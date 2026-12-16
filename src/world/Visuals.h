#pragma once

#include <SFML/Graphics.hpp>

class GameObject;

namespace WorldVisuals
{
float animationTime() noexcept;

void drawObject(sf::RenderTarget& target,
                const GameObject& object,
                float scrollOffset,
                int levelId);

void drawRunner(sf::RenderTarget& target,
                sf::Vector2f position,
                float width,
                float height,
                bool grounded,
                bool descending,
                bool sliding,
                bool protectedFromDamage,
                bool idlePose = false);
}
