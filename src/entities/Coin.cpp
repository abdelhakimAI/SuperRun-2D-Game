#include "Coin.h"

#include <utility>

Coin::Coin(std::string id, sf::FloatRect bounds)
    : GameObject(std::move(id), ObjectType::Coin, bounds)
{
}

int Coin::getValue() const noexcept
{
    return Value;
}

bool Coin::collect() noexcept
{
    if (!active_)
        return false;

    active_ = false;
    return true;
}

void Coin::draw(sf::RenderTarget& target, float scrollOffset) const
{
    if (!active_)
        return;

    const sf::FloatRect screen = getScreenBounds(scrollOffset);
    sf::CircleShape shape(screen.size.x / 2.0F);
    shape.setPosition(screen.position);
    shape.setFillColor(sf::Color(255, 210, 83));
    shape.setOutlineThickness(2.0F);
    shape.setOutlineColor(sf::Color(155, 102, 30));
    target.draw(shape);
}

void Coin::reset()
{
    GameObject::reset();
}
