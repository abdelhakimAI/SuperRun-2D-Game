#include "Exit.h"

#include <utility>

Exit::Exit(std::string id, sf::FloatRect bounds)
    : GameObject(std::move(id), ObjectType::Exit, bounds)
{
}

void Exit::draw(sf::RenderTarget& target, float scrollOffset) const
{
    if (!active_)
        return;

    const sf::FloatRect screen = getScreenBounds(scrollOffset);

    sf::RectangleShape pole({7.0F, screen.size.y});
    pole.setPosition(screen.position);
    pole.setFillColor(sf::Color(225, 231, 240));
    target.draw(pole);

    sf::ConvexShape flag;
    flag.setPointCount(3);
    flag.setPoint(0, {7.0F, 0.0F});
    flag.setPoint(1, {screen.size.x, 12.0F});
    flag.setPoint(2, {7.0F, 28.0F});
    flag.setPosition(screen.position);
    flag.setFillColor(sf::Color(255, 210, 83));
    target.draw(flag);
}
