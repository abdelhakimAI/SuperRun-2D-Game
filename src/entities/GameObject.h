#pragma once

#include <SFML/Graphics.hpp>

#include <string>

enum class ObjectType
{
    Platform,
    Enemy,
    Coin,
    Hazard,
    LowObstacle,
    Exit
};

// Base class for world-space objects. Level converts X to screen space once
// through getScreenBounds(scrollOffset) before collision tests/drawing.
class GameObject
{
public:
    GameObject(std::string id, ObjectType type, sf::FloatRect bounds);
    virtual ~GameObject() = default;

    const std::string& getId() const noexcept;
    ObjectType getType() const noexcept;
    sf::FloatRect getBounds() const noexcept;
    sf::FloatRect getScreenBounds(float scrollOffset) const noexcept;

    bool isActive() const noexcept;
    void setActive(bool active) noexcept;

    virtual void update(float deltaSeconds);
    virtual void draw(sf::RenderTarget& target, float scrollOffset) const = 0;
    virtual void reset();

protected:
    void setBounds(sf::FloatRect bounds) noexcept;

    std::string id_;
    ObjectType type_;
    sf::FloatRect bounds_;
    sf::FloatRect initialBounds_;
    bool active_{true};
};
