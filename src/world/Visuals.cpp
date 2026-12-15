#include "Visuals.h"

#include "../entities/GameObject.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace
{
constexpr float Pi = 3.14159265359F;

sf::Clock& sharedClock()
{
    static sf::Clock clock;
    return clock;
}

sf::Color mix(sf::Color a, sf::Color b, float amount)
{
    amount = std::clamp(amount, 0.0F, 1.0F);
    const auto channel = [amount](std::uint8_t x, std::uint8_t y)
    {
        return static_cast<std::uint8_t>(static_cast<float>(x) +
                                      (static_cast<float>(y) - x) * amount);
    };
    return {channel(a.r, b.r), channel(a.g, b.g), channel(a.b, b.b),
            channel(a.a, b.a)};
}

void drawRounded(sf::RenderTarget& target,
                 sf::Vector2f position,
                 sf::Vector2f size,
                 float radius,
                 sf::Color color)
{
    radius = std::clamp(radius, 0.0F, std::min(size.x, size.y) * 0.5F);
    if (radius <= 0.5F)
    {
        sf::RectangleShape rectangle(size);
        rectangle.setPosition(position);
        rectangle.setFillColor(color);
        target.draw(rectangle);
        return;
    }

    sf::RectangleShape horizontal({size.x - 2.0F * radius, size.y});
    horizontal.setPosition({position.x + radius, position.y});
    horizontal.setFillColor(color);
    target.draw(horizontal);

    sf::RectangleShape vertical({size.x, size.y - 2.0F * radius});
    vertical.setPosition({position.x, position.y + radius});
    vertical.setFillColor(color);
    target.draw(vertical);

    sf::CircleShape corner(radius, 24);
    corner.setFillColor(color);
    corner.setPosition(position);
    target.draw(corner);
    corner.setPosition({position.x + size.x - 2.0F * radius, position.y});
    target.draw(corner);
    corner.setPosition({position.x, position.y + size.y - 2.0F * radius});
    target.draw(corner);
    corner.setPosition({position.x + size.x - 2.0F * radius,
                        position.y + size.y - 2.0F * radius});
    target.draw(corner);
}

void drawSegment(sf::RenderTarget& target,
                 sf::Vector2f from,
                 sf::Vector2f to,
                 float thickness,
                 sf::Color color)
{
    const sf::Vector2f delta = to - from;
    const float length = std::sqrt(delta.x * delta.x + delta.y * delta.y);
    if (length <= 0.1F)
        return;

    sf::RectangleShape segment({thickness, length});
    segment.setOrigin({thickness * 0.5F, 0.0F});
    segment.setPosition(from);
    segment.setRotation(sf::degrees(std::atan2(delta.y, delta.x) * 180.0F / Pi - 90.0F));
    segment.setFillColor(color);
    target.draw(segment);

    sf::CircleShape cap(thickness * 0.5F, 16);
    cap.setOrigin({thickness * 0.5F, thickness * 0.5F});
    cap.setFillColor(color);
    cap.setPosition(from);
    target.draw(cap);
    cap.setPosition(to);
    target.draw(cap);
}

void drawSparkle(sf::RenderTarget& target, sf::Vector2f center, float radius,
                 sf::Color color)
{
    sf::ConvexShape sparkle;
    sparkle.setPointCount(8);
    sparkle.setPoint(0, {radius * 0.30F, 0.0F});
    sparkle.setPoint(1, {radius * 0.56F, radius * 0.44F});
    sparkle.setPoint(2, {radius, radius * 0.50F});
    sparkle.setPoint(3, {radius * 0.56F, radius * 0.60F});
    sparkle.setPoint(4, {radius * 0.50F, radius});
    sparkle.setPoint(5, {radius * 0.42F, radius * 0.60F});
    sparkle.setPoint(6, {0.0F, radius * 0.50F});
    sparkle.setPoint(7, {radius * 0.42F, radius * 0.40F});
    sparkle.setOrigin({radius * 0.5F, radius * 0.5F});
    sparkle.setPosition(center);
    sparkle.setFillColor(color);
    target.draw(sparkle);
}

void drawPlatform(sf::RenderTarget& target, sf::FloatRect rect, int levelId)
{
    const sf::Color body = levelId == 2 ? sf::Color(151, 91, 53)
                          : levelId == 3 ? sf::Color(56, 111, 126)
                                         : sf::Color(70, 111, 100);
    const sf::Color edge = levelId == 2 ? sf::Color(101, 61, 45)
                          : levelId == 3 ? sf::Color(34, 76, 98)
                                         : sf::Color(36, 77, 75);
    const sf::Color top = levelId == 2 ? sf::Color(239, 176, 91)
                         : levelId == 3 ? sf::Color(131, 204, 195)
                                        : sf::Color(150, 204, 137);
    const float radius = std::min(10.0F, rect.size.y * 0.30F);

    drawRounded(target, {rect.position.x, rect.position.y + 4.0F}, rect.size,
                radius, edge);
    drawRounded(target, rect.position,
                {rect.size.x, std::max(8.0F, rect.size.y - 3.0F)}, radius, body);
    drawRounded(target, rect.position, {rect.size.x, std::min(9.0F, rect.size.y)},
                radius, top);

    const float stride = std::max(22.0F, rect.size.y * 1.2F);
    for (float x = rect.position.x + 15.0F; x < rect.position.x + rect.size.x - 8.0F; x += stride)
    {
        sf::CircleShape rivet(2.0F, 12);
        rivet.setPosition({x, rect.position.y + std::min(16.0F, rect.size.y * 0.58F)});
        rivet.setFillColor(mix(body, sf::Color::White, 0.32F));
        target.draw(rivet);
    }
}

void drawCoin(sf::RenderTarget& target, sf::FloatRect rect, float time)
{
    const float width = std::max(8.0F, rect.size.x);
    const float height = std::max(8.0F, rect.size.y);
    const float bob = std::sin(time * 9.0F + rect.position.x * 0.02F) * 6.5F;
    const float spin = std::max(0.12F, std::abs(std::cos(time * 13.0F + rect.position.x * 0.01F)));
    const sf::Vector2f center(rect.position.x + width * 0.5F,
                              rect.position.y + height * 0.5F + bob);
    const float radius = std::min(width, height) * 0.5F;

    sf::CircleShape halo(radius + 7.0F, 32);
    halo.setOrigin({radius + 7.0F, radius + 7.0F});
    halo.setPosition(center);
    halo.setFillColor(sf::Color(255, 218, 93, 34));
    target.draw(halo);

    sf::CircleShape coin(radius, 40);
    coin.setOrigin({radius, radius});
    coin.setPosition(center);
    coin.setScale({spin, 1.0F});
    coin.setFillColor(sf::Color(255, 196, 56));
    coin.setOutlineThickness(2.0F);
    coin.setOutlineColor(sf::Color(255, 238, 166));
    target.draw(coin);

    sf::CircleShape core(radius * 0.60F, 32);
    core.setOrigin({radius * 0.60F, radius * 0.60F});
    core.setPosition(center);
    core.setScale({spin, 1.0F});
    core.setFillColor(sf::Color(245, 161, 37));
    target.draw(core);
    drawSparkle(target, {center.x - radius * 0.22F, center.y - radius * 0.25F},
                std::max(5.0F, radius * 0.48F), sf::Color(255, 255, 226));
}

void drawEnemy(sf::RenderTarget& target, sf::FloatRect rect, float time)
{
    const float width = std::max(22.0F, rect.size.x);
    const float height = std::max(24.0F, rect.size.y);
    const float bounce = std::abs(std::sin(time * 13.0F + rect.position.x * 0.015F)) * 4.5F;
    const float squash = 1.0F - bounce * 0.012F;
    const sf::Vector2f bodyPos(rect.position.x, rect.position.y + bounce);

    sf::CircleShape shadow(width * 0.48F, 30);
    shadow.setOrigin({width * 0.48F, width * 0.22F});
    shadow.setPosition({rect.position.x + width * 0.5F, rect.position.y + height + 1.0F});
    shadow.setScale({1.0F, 0.32F});
    shadow.setFillColor(sf::Color(33, 44, 64, 52));
    target.draw(shadow);

    drawRounded(target, {bodyPos.x, bodyPos.y + height * 0.24F},
                {width, height * 0.72F * squash}, std::min(width, height) * 0.30F,
                sf::Color(197, 82, 96));

    sf::CircleShape ear(height * 0.18F, 24);
    ear.setPosition({bodyPos.x + width * 0.08F, bodyPos.y + height * 0.12F});
    ear.setFillColor(sf::Color(225, 111, 122));
    target.draw(ear);
    ear.setPosition({bodyPos.x + width * 0.62F, bodyPos.y + height * 0.12F});
    target.draw(ear);

    sf::CircleShape eye(std::max(2.0F, width * 0.055F), 20);
    eye.setFillColor(sf::Color(255, 248, 230));
    eye.setPosition({bodyPos.x + width * 0.30F, bodyPos.y + height * 0.44F});
    target.draw(eye);
    eye.setPosition({bodyPos.x + width * 0.62F, bodyPos.y + height * 0.44F});
    target.draw(eye);

    sf::CircleShape pupil(std::max(1.3F, width * 0.028F), 16);
    pupil.setFillColor(sf::Color(45, 49, 73));
    pupil.setPosition({bodyPos.x + width * 0.36F, bodyPos.y + height * 0.48F});
    target.draw(pupil);
    pupil.setPosition({bodyPos.x + width * 0.68F, bodyPos.y + height * 0.48F});
    target.draw(pupil);

    sf::RectangleShape foot({width * 0.29F, std::max(4.0F, height * 0.10F)});
    foot.setFillColor(sf::Color(67, 50, 70));
    foot.setPosition({bodyPos.x + width * 0.09F, bodyPos.y + height * 0.88F});
    target.draw(foot);
    foot.setPosition({bodyPos.x + width * 0.60F, bodyPos.y + height * 0.88F});
    target.draw(foot);
}

void drawHazard(sf::RenderTarget& target, sf::FloatRect rect, float time)
{
    const float pulse = 0.72F + (std::sin(time * 8.0F + rect.position.x * 0.01F) + 1.0F) * 0.10F;
    const sf::Color glow(255, 95, 79, static_cast<std::uint8_t>(45.0F + pulse * 55.0F));
    sf::RectangleShape aura({rect.size.x + 16.0F, rect.size.y + 10.0F});
    aura.setPosition({rect.position.x - 8.0F, rect.position.y - 6.0F});
    aura.setFillColor(glow);
    target.draw(aura);

    sf::RectangleShape base({rect.size.x, std::max(6.0F, rect.size.y * 0.20F)});
    base.setPosition({rect.position.x, rect.position.y + rect.size.y * 0.80F});
    base.setFillColor(sf::Color(105, 55, 74));
    target.draw(base);

    const int count = std::max(1, static_cast<int>(rect.size.x / 22.0F));
    const float spikeWidth = rect.size.x / static_cast<float>(count);
    for (int i = 0; i < count; ++i)
    {
        const float x = rect.position.x + spikeWidth * static_cast<float>(i);
        sf::ConvexShape spike;
        spike.setPointCount(4);
        spike.setPoint(0, {0.0F, rect.size.y});
        spike.setPoint(1, {spikeWidth * 0.50F, rect.size.y * 0.12F});
        spike.setPoint(2, {spikeWidth * 0.67F, 0.0F});
        spike.setPoint(3, {spikeWidth, rect.size.y});
        spike.setPosition({x, rect.position.y});
        spike.setFillColor(mix(sf::Color(212, 70, 88), sf::Color(255, 145, 119), pulse));
        target.draw(spike);
    }
}

void drawLowObstacle(sf::RenderTarget& target, sf::FloatRect rect, int levelId,
                     float time)
{
    const sf::Color fill = levelId == 2 ? sf::Color(182, 102, 54)
                          : levelId == 3 ? sf::Color(61, 121, 142)
                                         : sf::Color(196, 119, 83);
    const sf::Color edge = levelId == 2 ? sf::Color(111, 63, 47)
                          : levelId == 3 ? sf::Color(31, 76, 104)
                                         : sf::Color(113, 69, 66);
    const float sheen = (std::sin(time * 6.0F + rect.position.x * 0.02F) + 1.0F) * 0.5F;

    drawRounded(target, {rect.position.x, rect.position.y + 3.0F}, rect.size,
                std::min(8.0F, rect.size.y * 0.2F), edge);
    drawRounded(target, rect.position, {rect.size.x, rect.size.y - 3.0F},
                std::min(8.0F, rect.size.y * 0.2F), fill);

    sf::RectangleShape band({std::max(4.0F, rect.size.x * 0.12F), rect.size.y * 0.56F});
    band.setPosition({rect.position.x + rect.size.x * 0.43F, rect.position.y + rect.size.y * 0.20F});
    band.setFillColor(mix(fill, sf::Color(255, 229, 176, 150), sheen * 0.5F));
    target.draw(band);
    drawSparkle(target, {rect.position.x + rect.size.x * 0.78F,
                         rect.position.y + rect.size.y * 0.28F},
                8.0F, sf::Color(255, 235, 199, 190));
}

void drawExit(sf::RenderTarget& target, sf::FloatRect rect, float time)
{
    const float pulse = 0.5F + 0.5F * std::sin(time * 7.0F);
    sf::CircleShape glow(rect.size.y * (0.60F + pulse * 0.08F), 40);
    glow.setOrigin({glow.getRadius(), glow.getRadius()});
    glow.setPosition({rect.position.x + rect.size.x * 0.55F,
                      rect.position.y + rect.size.y * 0.52F});
    glow.setFillColor(sf::Color(105, 244, 216, 40));
    target.draw(glow);

    sf::RectangleShape pole({std::max(5.0F, rect.size.x * 0.10F), rect.size.y});
    pole.setPosition(rect.position);
    pole.setFillColor(sf::Color(245, 236, 211));
    target.draw(pole);

    sf::ConvexShape flag;
    flag.setPointCount(6);
    flag.setPoint(0, {pole.getSize().x, 0.0F});
    flag.setPoint(1, {rect.size.x, 8.0F});
    flag.setPoint(2, {rect.size.x - 7.0F + pulse * 4.0F, 19.0F});
    flag.setPoint(3, {rect.size.x, 30.0F});
    flag.setPoint(4, {pole.getSize().x, 39.0F});
    flag.setPoint(5, {pole.getSize().x, 0.0F});
    flag.setPosition(rect.position);
    flag.setFillColor(sf::Color(246, 187, 72));
    target.draw(flag);

    drawSparkle(target, {rect.position.x + rect.size.x * 0.54F,
                         rect.position.y + rect.size.y * 0.30F},
                9.0F, sf::Color(255, 255, 221));
}
} // namespace

float WorldVisuals::animationTime() noexcept
{
    return sharedClock().getElapsedTime().asSeconds();
}

void WorldVisuals::drawObject(sf::RenderTarget& target,
                              const GameObject& object,
                              float scrollOffset,
                              int levelId)
{
    if (!object.isActive())
        return;

    const sf::FloatRect rect = object.getScreenBounds(scrollOffset);
    const auto viewport = target.getSize();
    if (rect.position.x + rect.size.x < -80.0F ||
        rect.position.x > static_cast<float>(viewport.x) + 80.0F)
        return;

    const float time = animationTime();
    switch (object.getType())
    {
        case ObjectType::Platform:
            drawPlatform(target, rect, levelId);
            break;
        case ObjectType::Enemy:
            drawEnemy(target, rect, time);
            break;
        case ObjectType::Coin:
            drawCoin(target, rect, time);
            break;
        case ObjectType::Hazard:
            drawHazard(target, rect, time);
            break;
        case ObjectType::LowObstacle:
            drawLowObstacle(target, rect, levelId, time);
            break;
        case ObjectType::Exit:
            drawExit(target, rect, time);
            break;
    }
}

void WorldVisuals::drawRunner(sf::RenderTarget& target,
                              sf::Vector2f position,
                              float width,
                              float height,
                              bool grounded,
                              bool descending,
                              bool sliding,
                              bool protectedFromDamage)
{
    const float time = animationTime();
    const float stride = std::sin(time * 21.0F);
    const float bob = grounded && !sliding ? std::abs(std::sin(time * 21.0F)) * 3.8F : 0.0F;
    const float h = sliding ? std::min(height, 40.0F) : height + 6.0F;
    const float w = width + (sliding ? 12.0F : 4.0F);
    const float x = position.x - (w - width) * 0.5F;
    const float y = position.y + height - h - bob;
    const sf::Vector2f shadowCenter(position.x + width * 0.5F,
                                    position.y + height + 1.0F);

    sf::CircleShape shadow(width * 0.55F, 36);
    shadow.setOrigin({width * 0.55F, width * 0.20F});
    shadow.setPosition(shadowCenter);
    shadow.setScale({grounded ? 1.0F : 0.72F, grounded ? 0.34F : 0.22F});
    shadow.setFillColor(sf::Color(28, 47, 71, 58));
    target.draw(shadow);

    if (protectedFromDamage)
    {
        const float shieldPulse = 0.5F + 0.5F * std::sin(time * 12.0F);
        sf::CircleShape shield(width * (0.72F + shieldPulse * 0.05F), 48);
        shield.setOrigin({shield.getRadius(), shield.getRadius()});
        shield.setPosition({x + w * 0.5F, y + h * 0.52F});
        shield.setFillColor(sf::Color(108, 226, 255, 22));
        shield.setOutlineThickness(2.0F);
        shield.setOutlineColor(sf::Color(128, 235, 255, 150));
        target.draw(shield);
    }

    const sf::Color trousers(48, 69, 100);
    const sf::Color shoe(248, 240, 220);
    const float hipY = y + h * (sliding ? 0.78F : 0.72F);
    const float legSwing = grounded && !sliding ? stride * 12.0F : 0.0F;
    const sf::Vector2f leftHip(x + w * 0.40F, hipY);
    const sf::Vector2f rightHip(x + w * 0.63F, hipY);
    sf::Vector2f leftFoot(x + w * 0.35F + legSwing, y + h * 0.98F);
    sf::Vector2f rightFoot(x + w * 0.68F - legSwing, y + h * 0.98F);
    if (!grounded && !sliding)
    {
        const float tuck = descending ? 5.0F : -5.0F;
        leftFoot = {x + w * 0.25F, y + h * 0.89F + tuck};
        rightFoot = {x + w * 0.77F, y + h * 0.87F - tuck};
    }
    if (sliding)
    {
        leftFoot = {x + w * 0.18F, y + h * 0.91F};
        rightFoot = {x + w * 0.78F, y + h * 0.91F};
    }

    drawSegment(target, leftHip, leftFoot, h * 0.13F, trousers);
    drawSegment(target, rightHip, rightFoot, h * 0.13F, trousers);
    drawRounded(target, {leftFoot.x - 7.0F, leftFoot.y - 2.0F},
                {width * 0.34F, std::max(7.0F, h * 0.12F)}, 6.0F, shoe);
    drawRounded(target, {rightFoot.x - 3.0F, rightFoot.y - 2.0F},
                {width * 0.34F, std::max(7.0F, h * 0.12F)}, 6.0F, shoe);

    const sf::Vector2f torsoPos(x + w * 0.22F, y + h * 0.35F);
    drawRounded(target, {torsoPos.x + w * 0.55F, torsoPos.y + h * 0.08F},
                {w * 0.30F, h * 0.39F}, 8.0F, sf::Color(226, 117, 73));
    drawRounded(target, torsoPos, {w * 0.62F, h * 0.46F}, 11.0F,
                sf::Color(248, 153, 96));
    drawRounded(target, {torsoPos.x + w * 0.05F, torsoPos.y + h * 0.06F},
                {w * 0.49F, h * 0.12F}, 5.0F, sf::Color(255, 195, 126));

    const float armSwing = grounded && !sliding ? stride * 20.0F : (descending ? 21.0F : -21.0F);
    drawSegment(target, {torsoPos.x + 3.0F, torsoPos.y + h * 0.13F},
                {torsoPos.x - 5.0F - armSwing * 0.16F, torsoPos.y + h * 0.34F},
                h * 0.105F, sf::Color(240, 177, 131));
    drawSegment(target, {torsoPos.x + w * 0.57F, torsoPos.y + h * 0.13F},
                {torsoPos.x + w * 0.69F + armSwing * 0.16F, torsoPos.y + h * 0.30F},
                h * 0.105F, sf::Color(240, 177, 131));

    const float headRadius = h * 0.21F;
    sf::CircleShape head(headRadius, 40);
    head.setPosition({x + w * 0.36F, y + h * 0.06F});
    head.setFillColor(sf::Color(246, 190, 148));
    head.setOutlineThickness(1.3F);
    head.setOutlineColor(sf::Color(117, 76, 76));
    target.draw(head);

    sf::CircleShape hair(headRadius * 0.88F, 32);
    hair.setScale({1.0F, 0.58F});
    hair.setPosition({x + w * 0.34F, y + h * 0.045F});
    hair.setFillColor(sf::Color(52, 57, 80));
    target.draw(hair);

    sf::CircleShape fringe(headRadius * 0.37F, 24);
    fringe.setPosition({x + w * 0.62F, y + h * 0.12F});
    fringe.setFillColor(sf::Color(52, 57, 80));
    target.draw(fringe);

    const float eyeRadius = std::max(1.8F, h * 0.026F);
    sf::CircleShape eye(eyeRadius, 18);
    eye.setFillColor(sf::Color(48, 49, 67));
    eye.setPosition({x + w * 0.58F, y + h * 0.20F});
    target.draw(eye);
    sf::CircleShape shine(eyeRadius * 0.38F, 12);
    shine.setFillColor(sf::Color::White);
    shine.setPosition({x + w * 0.60F, y + h * 0.205F});
    target.draw(shine);

    sf::CircleShape cheek(std::max(2.5F, h * 0.04F), 18);
    cheek.setFillColor(sf::Color(235, 126, 119, 150));
    cheek.setPosition({x + w * 0.68F, y + h * 0.245F});
    target.draw(cheek);

    sf::RectangleShape scarf({w * 0.38F, h * 0.075F});
    scarf.setPosition({x + w * 0.44F, y + h * 0.34F});
    scarf.setFillColor(sf::Color(65, 184, 170));
    target.draw(scarf);
}

