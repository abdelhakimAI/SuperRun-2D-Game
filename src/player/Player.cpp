#include "Player.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr float GravityFallback = 1600.0F;
constexpr float JumpFallback = 640.0F;
constexpr float ProtectionFallback = 1.5F;
}

Player::Player(sf::Vector2f spawnPoint)
    : position_(spawnPoint)
{
    previousBounds_ = getBounds();
}

bool Player::update(float deltaSeconds, const InputState& input, const GameConfig& config)
{
    if (!std::isfinite(deltaSeconds) || deltaSeconds <= 0.0F)
        return false;

    previousBounds_ = getBounds();

    if (protectionTimer_ > 0.0F)
        protectionTimer_ = std::max(0.0F, protectionTimer_ - deltaSeconds);

    if (sliding_)
    {
        slideTimer_ = std::max(0.0F, slideTimer_ - deltaSeconds);
        if (slideTimer_ <= 0.0F)
            finishSlide();
    }

    if (input.slidePressed && grounded_ && !sliding_)
        startSlide(config.slideDuration);

    bool jumped = false;
    if (input.jumpPressed && grounded_ && !sliding_)
    {
        grounded_ = false;
        const float jumpVelocity = config.jumpVelocity > 0.0F
            ? config.jumpVelocity : JumpFallback;
        velocity_.y = -jumpVelocity;
        jumped = true;
    }

    if (!grounded_)
    {
        const float gravity = config.gravity > 0.0F ? config.gravity : GravityFallback;
        velocity_.y += gravity * deltaSeconds;
        position_.y += velocity_.y * deltaSeconds;
    }
    else
    {
        velocity_.y = 0.0F;
    }

    return jumped;
}

void Player::draw(sf::RenderTarget& target) const
{
    if (isProtected())
    {
        sf::CircleShape shield(Width * 0.72F);
        shield.setOrigin({Width * 0.72F, Width * 0.72F});
        shield.setPosition({position_.x + Width / 2.0F, position_.y + getBounds().size.y / 2.0F});
        shield.setFillColor(sf::Color::Transparent);
        shield.setOutlineThickness(3.0F);
        shield.setOutlineColor(sf::Color(120, 235, 255, 190));
        target.draw(shield);
    }

    const float bodyHeight = sliding_ ? SlideHeight : Height;
    sf::RectangleShape body({Width, bodyHeight});
    body.setPosition(position_);
    body.setFillColor(sf::Color(57, 191, 176));
    body.setOutlineThickness(2.0F);
    body.setOutlineColor(sf::Color(20, 55, 72));
    target.draw(body);

    const float eyeY = position_.y + (sliding_ ? 8.0F : 13.0F);
    sf::CircleShape eye(3.5F);
    eye.setFillColor(sf::Color(20, 35, 50));
    eye.setPosition({position_.x + 34.0F, eyeY});
    target.draw(eye);
    eye.setPosition({position_.x + 43.0F, eyeY});
    target.draw(eye);
}

sf::FloatRect Player::getBounds() const noexcept
{
    return {{position_.x, position_.y}, {Width, sliding_ ? SlideHeight : Height}};
}

sf::FloatRect Player::getPreviousBounds() const noexcept
{
    return previousBounds_;
}

sf::Vector2f Player::getPosition() const noexcept
{
    return position_;
}

bool Player::isGrounded() const noexcept
{
    return grounded_;
}

bool Player::isDescending() const noexcept
{
    return velocity_.y > 0.0F;
}

bool Player::isSliding() const noexcept
{
    return sliding_;
}

bool Player::isProtected() const noexcept
{
    return protectionTimer_ > 0.0F;
}

void Player::landOn(float platformTop) noexcept
{
    position_.y = platformTop - getBounds().size.y;
    velocity_.y = 0.0F;
    grounded_ = true;
}

void Player::releaseGround() noexcept
{
    grounded_ = false;
}

void Player::stompBounce() noexcept
{
    grounded_ = false;
    velocity_.y = -std::max(260.0F, JumpFallback * 0.58F);
}

void Player::respawn(sf::Vector2f spawnPoint, const GameConfig& config) noexcept
{
    finishSlide();
    position_ = spawnPoint;
    velocity_ = {0.0F, 0.0F};
    grounded_ = true;
    protectionTimer_ = config.protectionDuration > 0.0F
        ? config.protectionDuration : ProtectionFallback;
    previousBounds_ = getBounds();
}

void Player::resetForLevel(sf::Vector2f spawnPoint, const GameConfig& config) noexcept
{
    respawn(spawnPoint, config);
}

void Player::startSlide(float duration) noexcept
{
    sliding_ = true;
    slideTimer_ = duration > 0.0F ? duration : 0.5F;
    position_.y += Height - SlideHeight;
}

void Player::finishSlide() noexcept
{
    if (sliding_)
        position_.y -= Height - SlideHeight;

    sliding_ = false;
    slideTimer_ = 0.0F;
}
