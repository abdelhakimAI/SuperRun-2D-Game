#include "LowObstacle.h"

#include <utility>

LowObstacle::LowObstacle(std::string id, sf::FloatRect bounds)
    : GameObject(std::move(id), ObjectType::LowObstacle, bounds)
{
}

void LowObstacle::draw(sf::RenderTarget& target, float scrollOffset) const
{
    if (!active_)
        return;

    const sf::FloatRect screen = getScreenBounds(scrollOffset);
    sf::RectangleShape shape(screen.size);
    shape.setPosition(screen.position);
    shape.setFillColor(sf::Color(110, 129, 155));
    shape.setOutlineThickness(2.0F);
    shape.setOutlineColor(sf::Color(37, 52, 76));
    target.draw(shape);
}
