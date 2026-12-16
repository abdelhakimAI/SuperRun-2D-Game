#include "Visuals.h"

#include "../entities/GameObject.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <initializer_list>

namespace
{
constexpr float Pi = 3.14159265359F;

sf::Clock& sharedClock()
{
    static sf::Clock clock;
    return clock;
}

struct RunnerArtwork
{
    sf::Texture idle;
    sf::Texture run;
    sf::Texture jump;
    std::array<sf::Texture, 8> runCycle;
    bool ready = false;
    bool cycleReady = false;

    RunnerArtwork()
    {
        const auto load = [](sf::Texture& texture, const char* name)
        {
            for (const std::string& root : {std::string("assets/player/"),
                                            std::string("../assets/player/"),
                                            std::string("../../assets/player/")})
            {
                if (texture.loadFromFile(root + name))
                {
                    texture.setSmooth(true);
                    return true;
                }
            }
            return false;
        };
        ready = load(idle, "runner_idle.png") && load(run, "runner_run.png") &&
                load(jump, "runner_jump.png");
        cycleReady = ready;
        for (std::size_t frame = 0; frame < runCycle.size(); ++frame)
        {
            const std::string file = "runner_run_" + std::to_string(frame) + ".png";
            if (!load(runCycle[frame], file.c_str()))
                cycleReady = false;
        }
    }
};

RunnerArtwork& runnerArtwork()
{
    static RunnerArtwork artwork;
    return artwork;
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
                              bool protectedFromDamage,
                              bool idlePose)
{
    const float time = animationTime();
    auto& artwork = runnerArtwork();
    if (artwork.ready)
    {
        const float bob = grounded && !sliding && !idlePose
                              ? std::abs(std::sin(time * 15.5F)) * height * 0.018F
                              : std::sin(time * 2.8F) * height * 0.008F;
        const std::size_t runFrame = static_cast<std::size_t>(std::floor(time * 24.0F)) %
                                     artwork.runCycle.size();
        const sf::Texture& texture = idlePose ? artwork.idle :
                                     grounded ? (artwork.cycleReady && !sliding
                                                     ? artwork.runCycle[runFrame]
                                                     : artwork.run)
                                              : artwork.jump;
        sf::Sprite character(texture);
        const auto textureSize = texture.getSize();
        const float fit = std::min(width / static_cast<float>(textureSize.x),
                                   height / static_cast<float>(textureSize.y));
        float scaleX = fit;
        float scaleY = fit;
        if (sliding && grounded)
            scaleY *= 0.58F;
        const float drawnWidth = static_cast<float>(textureSize.x) * scaleX;
        const float drawnHeight = static_cast<float>(textureSize.y) * scaleY;
        const float left = position.x + (width - drawnWidth) * 0.5F;
        const float top = position.y + height - drawnHeight - bob;

        sf::CircleShape shadow(width * 0.42F, 48);
        shadow.setOrigin({width * 0.42F, width * 0.15F});
        shadow.setPosition({position.x + width * 0.5F, position.y + height + 2.0F});
        shadow.setScale({grounded ? 1.0F : 0.72F, grounded ? 0.38F : 0.24F});
        shadow.setFillColor(sf::Color(25, 39, 62, 62));
        target.draw(shadow);

        if (protectedFromDamage)
        {
            const float pulse = 0.5F + 0.5F * std::sin(time * 9.0F);
            sf::CircleShape aura(width * (0.56F + pulse * 0.035F), 56);
            aura.setOrigin({aura.getRadius(), aura.getRadius()});
            aura.setPosition({position.x + width * 0.5F, position.y + height * 0.48F});
            aura.setFillColor(sf::Color(105, 222, 255, 25));
            aura.setOutlineThickness(std::max(1.0F, width * 0.018F));
            aura.setOutlineColor(sf::Color(132, 232, 255, 155));
            target.draw(aura);
        }

        character.setScale({scaleX, scaleY});
        character.setPosition({left, top});
        target.draw(character);
        return;
    }

    const float stride = std::sin(time * 15.5F);
    const float bounce = grounded && !sliding ? std::abs(std::sin(time * 15.5F)) * height * 0.018F : 0.0F;
    const float drawHeight = sliding ? std::min(height, 50.0F) : height;
    const float scaleX = width / 100.0F;
    const float scaleY = drawHeight / 150.0F;
    const float left = position.x - (sliding ? width * 0.08F : 0.0F);
    const float top = position.y + height - drawHeight - bounce;
    const auto point = [&](float x, float y)
    {
        return sf::Vector2f(left + x * scaleX, top + y * scaleY);
    };
    const auto oval = [&](float x, float y, float radiusX, float radiusY,
                          sf::Color fill, sf::Color outline = sf::Color::Transparent,
                          float outlineWidth = 0.0F)
    {
        sf::CircleShape shape(1.0F, 40);
        shape.setOrigin({1.0F, 1.0F});
        shape.setPosition(point(x, y));
        shape.setScale({radiusX * scaleX, radiusY * scaleY});
        shape.setFillColor(fill);
        if (outlineWidth > 0.0F)
        {
            shape.setOutlineThickness(outlineWidth * scaleX);
            shape.setOutlineColor(outline);
        }
        target.draw(shape);
    };
    const auto panel = [&](float x, float y, float w, float h, float radius, sf::Color color)
    {
        drawRounded(target, point(x, y), {w * scaleX, h * scaleY}, radius * scaleX, color);
    };
    const auto polygon = [&](std::initializer_list<sf::Vector2f> points, sf::Color color)
    {
        sf::ConvexShape shape;
        shape.setPointCount(points.size());
        std::size_t i = 0;
        for (const auto& p : points)
            shape.setPoint(i++, point(p.x, p.y));
        shape.setFillColor(color);
        target.draw(shape);
    };

    const sf::Vector2f shadowCenter(left + width * 0.52F, position.y + height + 2.0F);
    sf::CircleShape shadow(width * 0.48F, 48);
    shadow.setOrigin({width * 0.48F, width * 0.17F});
    shadow.setPosition(shadowCenter);
    shadow.setScale({grounded ? 1.0F : 0.72F, grounded ? 0.38F : 0.24F});
    shadow.setFillColor(sf::Color(25, 39, 62, 62));
    target.draw(shadow);

    if (protectedFromDamage)
    {
        const float pulse = 0.5F + 0.5F * std::sin(time * 9.0F);
        sf::CircleShape aura(width * (0.56F + pulse * 0.035F), 56);
        aura.setOrigin({aura.getRadius(), aura.getRadius()});
        aura.setPosition(point(50.0F, 75.0F));
        aura.setFillColor(sf::Color(105, 222, 255, 25));
        aura.setOutlineThickness(2.0F * scaleX);
        aura.setOutlineColor(sf::Color(132, 232, 255, 155));
        target.draw(aura);
    }

    const float legMotion = grounded && !sliding ? stride : 0.0F;
    const float tuck = grounded ? 0.0F : (descending ? 10.0F : -7.0F);
    const sf::Vector2f leftHip = point(43.0F, 88.0F);
    const sf::Vector2f rightHip = point(60.0F, 88.0F);
    const sf::Vector2f leftKnee = point(39.0F + legMotion * 9.0F, 116.0F - tuck * 0.45F);
    const sf::Vector2f rightKnee = point(63.0F - legMotion * 9.0F, 116.0F + tuck * 0.45F);
    const sf::Vector2f leftFoot = point(35.0F + legMotion * 17.0F, 139.0F - tuck);
    const sf::Vector2f rightFoot = point(66.0F - legMotion * 17.0F, 139.0F + tuck);
    const sf::Color pants(35, 53, 86);
    const sf::Color pantsLight(55, 78, 115);
    drawSegment(target, leftHip, leftKnee, 13.0F * scaleX, pants);
    drawSegment(target, rightHip, rightKnee, 13.0F * scaleX, pants);
    drawSegment(target, leftKnee, leftFoot, 10.0F * scaleX, pants);
    drawSegment(target, rightKnee, rightFoot, 10.0F * scaleX, pants);
    drawSegment(target, point(41.0F + legMotion * 8.0F, 103.0F),
                point(42.0F + legMotion * 8.0F, 113.0F), 1.8F * scaleX, pantsLight);
    drawSegment(target, point(62.0F - legMotion * 8.0F, 103.0F),
                point(61.0F - legMotion * 8.0F, 113.0F), 1.8F * scaleX, pantsLight);

    const auto sneaker = [&](sf::Vector2f foot)
    {
        drawRounded(target, {foot.x - 9.0F * scaleX, foot.y - 2.5F * scaleY},
                    {22.0F * scaleX, 9.0F * scaleY}, 4.0F * scaleX,
                    sf::Color(249, 246, 235));
        drawRounded(target, {foot.x - 7.0F * scaleX, foot.y + 4.0F * scaleY},
                    {20.0F * scaleX, 3.0F * scaleY}, 1.5F * scaleX,
                    sf::Color(216, 76, 75));
        drawSegment(target, {foot.x - 2.0F * scaleX, foot.y + 0.5F * scaleY},
                    {foot.x + 5.0F * scaleX, foot.y + 0.5F * scaleY},
                    1.4F * scaleX, sf::Color(111, 143, 164));
    };
    sneaker(leftFoot);
    sneaker(rightFoot);

    const float scarfWave = std::sin(time * 8.0F) * (grounded ? 5.0F : 9.0F);
    polygon({{43.0F, 46.0F}, {30.0F, 43.0F}, {16.0F, 37.0F + scarfWave},
             {26.0F, 49.0F + scarfWave}, {39.0F, 53.0F}}, sf::Color(255, 245, 227));
    polygon({{48.0F, 47.0F}, {40.0F, 49.0F}, {34.0F, 68.0F + scarfWave * 0.5F},
             {43.0F, 62.0F + scarfWave * 0.5F}, {52.0F, 49.0F}}, sf::Color(246, 250, 245));

    const float armMotion = grounded && !sliding ? stride : (descending ? 0.5F : -0.45F);
    const sf::Vector2f leftShoulder = point(34.0F, 55.0F);
    const sf::Vector2f rightShoulder = point(70.0F, 55.0F);
    const sf::Vector2f leftElbow = point(23.0F - armMotion * 10.0F, 69.0F + armMotion * 3.0F);
    const sf::Vector2f rightElbow = point(82.0F + armMotion * 10.0F, 66.0F - armMotion * 3.0F);
    const sf::Vector2f leftHand = point(20.0F - armMotion * 15.0F, 84.0F + armMotion * 7.0F);
    const sf::Vector2f rightHand = point(86.0F + armMotion * 13.0F, 78.0F - armMotion * 7.0F);
    drawSegment(target, leftShoulder, leftElbow, 13.0F * scaleX, sf::Color(205, 55, 65));
    drawSegment(target, leftElbow, leftHand, 9.0F * scaleX, sf::Color(241, 177, 139));
    drawSegment(target, rightShoulder, rightElbow, 13.0F * scaleX, sf::Color(220, 64, 71));
    drawSegment(target, rightElbow, rightHand, 9.0F * scaleX, sf::Color(241, 177, 139));
    oval(20.0F - armMotion * 15.0F, 84.0F + armMotion * 7.0F,
         5.0F, 5.5F, sf::Color(247, 191, 153));
    oval(86.0F + armMotion * 13.0F, 78.0F - armMotion * 7.0F,
         5.0F, 5.5F, sf::Color(247, 191, 153));

    panel(29.0F, 47.0F, 47.0F, 43.0F, 13.0F, sf::Color(151, 42, 60));
    panel(31.0F, 48.0F, 43.0F, 40.0F, 12.0F, sf::Color(226, 59, 72));
    panel(35.0F, 51.0F, 10.0F, 32.0F, 4.0F, sf::Color(245, 90, 94));
    drawSegment(target, point(53.0F, 53.0F), point(52.0F, 84.0F),
                1.4F * scaleX, sf::Color(255, 190, 176));
    oval(62.0F, 79.0F, 2.3F, 2.3F, sf::Color(255, 214, 196));
    oval(62.0F, 70.0F, 2.3F, 2.3F, sf::Color(255, 214, 196));
    oval(46.0F, 49.0F, 6.0F, 5.0F, sf::Color(250, 250, 241));

    const float ponySwing = std::sin(time * 10.0F) * 5.0F;
    drawSegment(target, point(40.0F, 26.0F), point(22.0F, 23.0F + ponySwing),
                15.0F * scaleX, sf::Color(111, 46, 41));
    oval(19.0F, 22.0F + ponySwing, 9.0F, 8.5F, sf::Color(137, 52, 43));
    oval(31.0F, 23.0F, 25.0F, 25.0F, sf::Color(120, 48, 42));
    oval(53.0F, 29.0F, 18.0F, 21.0F, sf::Color(246, 197, 159),
         sf::Color(116, 69, 61), 1.0F);
    polygon({{37.0F, 26.0F}, {37.0F, 14.0F}, {43.0F, 7.0F}, {54.0F, 6.0F},
             {66.0F, 11.0F}, {73.0F, 20.0F}, {66.0F, 20.0F}, {58.0F, 16.0F},
             {51.0F, 20.0F}, {45.0F, 30.0F}}, sf::Color(121, 47, 41));
    oval(40.0F, 31.0F, 4.0F, 3.4F, sf::Color(121, 47, 41));
    oval(57.0F, 29.0F, 1.7F, 2.7F, sf::Color(49, 47, 53));
    oval(65.0F, 29.0F, 1.7F, 2.7F, sf::Color(49, 47, 53));
    oval(57.6F, 28.3F, 0.55F, 0.8F, sf::Color::White);
    oval(65.6F, 28.3F, 0.55F, 0.8F, sf::Color::White);
    oval(70.0F, 36.0F, 3.4F, 2.2F, sf::Color(237, 125, 128, 130));
    drawSegment(target, point(60.0F, 39.0F), point(66.0F, 40.0F),
                0.8F * scaleX, sf::Color(151, 76, 79));
    drawSegment(target, point(55.0F, 24.0F), point(59.0F, 23.0F),
                1.0F * scaleX, sf::Color(91, 49, 47));
    drawSegment(target, point(63.0F, 23.0F), point(67.0F, 24.0F),
                1.0F * scaleX, sf::Color(91, 49, 47));

    const float blink = std::fmod(time + 1.0F, 4.8F);
    if (blink > 4.62F)
    {
        drawSegment(target, point(55.0F, 29.0F), point(59.0F, 29.0F),
                    1.2F * scaleX, sf::Color(80, 53, 56));
        drawSegment(target, point(63.0F, 29.0F), point(67.0F, 29.0F),
                    1.2F * scaleX, sf::Color(80, 53, 56));
    }
}
