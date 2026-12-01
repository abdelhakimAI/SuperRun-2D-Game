#include "GameObject.h"

#include <utility>

GameObject::GameObject(std::string id, ObjectType type, sf::FloatRect bounds)
    : id_(std::move(id)),
      type_(type),
      bounds_(bounds),
      initialBounds_(bounds)
{
}

const std::string& GameObject::getId() const noexcept
{
    return id_;
}

ObjectType GameObject::getType() const noexcept
{
    return type_;
}

sf::FloatRect GameObject::getBounds() const noexcept
{
    return bounds_;
}

sf::FloatRect GameObject::getScreenBounds(float scrollOffset) const noexcept
{
    sf::FloatRect screenBounds = bounds_;
    screenBounds.position.x -= scrollOffset;
    return screenBounds;
}

bool GameObject::isActive() const noexcept
{
    return active_;
}

void GameObject::setActive(bool active) noexcept
{
    active_ = active;
}

void GameObject::update(float)
{
}

void GameObject::reset()
{
    bounds_ = initialBounds_;
    active_ = true;
}

void GameObject::setBounds(sf::FloatRect bounds) noexcept
{
    bounds_ = bounds;
}
