#include "Platform.h"

#include <utility>

Platform::Platform(std::string id, sf::FloatRect bounds, bool solid)
    : GameObject(std::move(id), ObjectType::Platform, bounds),
      solid_(solid)
{
}

bool Platform::isSolid() const noexcept
{
    return solid_;
}

void Platform::draw(sf::RenderTarget& target, float scrollOffset) const
{
    if (!active_)
        return;

    const sf::FloatRect screen = getScreenBounds(scrollOffset);
    sf::RectangleShape shape(screen.size);
    shape.setPosition(screen.position);
    shape.setFillColor(sf::Color(52, 88, 91));
    shape.setOutlineThickness(2.0F);
    shape.setOutlineColor(sf::Color(25, 48, 58));
    target.draw(shape);
}

void Platform::reset()
{
    GameObject::reset();
}
