#pragma once

#include "../core/GameConfig.h"
#include "../core/InputState.h"

#include <SFML/Graphics.hpp>

// Screen-space player. The player stays near the same X coordinate while Level
// scrolls world objects from right to left.
class Player
{
public:
    static constexpr float Width = 54.0F;
    static constexpr float Height = 62.0F;
    static constexpr float SlideHeight = 34.0F;

    explicit Player(sf::Vector2f spawnPoint = {220.0F, 558.0F});

    // Returns true when this frame starts a valid grounded jump.
    bool update(float deltaSeconds, const InputState& input, const GameConfig& config);
    void draw(sf::RenderTarget& target) const;

    sf::FloatRect getBounds() const noexcept;
    sf::FloatRect getPreviousBounds() const noexcept;
    sf::Vector2f getPosition() const noexcept;

    bool isGrounded() const noexcept;
    bool isDescending() const noexcept;
    bool isSliding() const noexcept;
    bool isProtected() const noexcept;

    void landOn(float platformTop) noexcept;
    void releaseGround() noexcept;
    void stompBounce() noexcept;
    void respawn(sf::Vector2f spawnPoint, const GameConfig& config) noexcept;
    void resetForLevel(sf::Vector2f spawnPoint, const GameConfig& config) noexcept;

private:
    void startSlide(float duration) noexcept;
    void finishSlide() noexcept;

    sf::Vector2f position_;
    sf::Vector2f velocity_{0.0F, 0.0F};
    sf::FloatRect previousBounds_{};
    bool grounded_{true};
    bool sliding_{false};
    float slideTimer_{0.0F};
    float protectionTimer_{0.0F};
};
