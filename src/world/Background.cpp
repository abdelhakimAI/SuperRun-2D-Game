#include "Background.h"

#include "Visuals.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace
{
constexpr float Pi = 3.14159265359F;

sf::Color blend(sf::Color a, sf::Color b, float t)
{
    t = std::clamp(t, 0.0F, 1.0F);
    const auto c = [t](std::uint8_t x, std::uint8_t y)
    {
        return static_cast<std::uint8_t>(static_cast<float>(x) +
                                      (static_cast<float>(y) - x) * t);
    };
    return {c(a.r, b.r), c(a.g, b.g), c(a.b, b.b), c(a.a, b.a)};
}

void polygon(sf::RenderTarget& target, const std::vector<sf::Vector2f>& points,
             sf::Color color)
{
    sf::ConvexShape shape;
    shape.setPointCount(points.size());
    for (std::size_t i = 0; i < points.size(); ++i)
        shape.setPoint(i, points[i]);
    shape.setFillColor(color);
    target.draw(shape);
}

void line(sf::RenderTarget& target, sf::Vector2f from, sf::Vector2f to,
          float thickness, sf::Color color)
{
    const sf::Vector2f delta = to - from;
    const float length = std::sqrt(delta.x * delta.x + delta.y * delta.y);
    if (length < 0.5F)
        return;
    sf::RectangleShape stroke({thickness, length});
    stroke.setOrigin({thickness * 0.5F, 0.0F});
    stroke.setPosition(from);
    stroke.setRotation(sf::degrees(std::atan2(delta.y, delta.x) * 180.0F / Pi - 90.0F));
    stroke.setFillColor(color);
    target.draw(stroke);
}

void circle(sf::RenderTarget& target, sf::Vector2f center, float radius, sf::Color color)
{
    sf::CircleShape shape(radius, 36);
    shape.setOrigin({radius, radius});
    shape.setPosition(center);
    shape.setFillColor(color);
    target.draw(shape);
}

void gradient(sf::RenderTarget& target, float width, float height,
              sf::Color top, sf::Color bottom)
{
    constexpr int bands = 32;
    const float bandHeight = height / static_cast<float>(bands) + 1.0F;
    for (int i = 0; i < bands; ++i)
    {
        const float t = static_cast<float>(i) / static_cast<float>(bands - 1);
        sf::RectangleShape band({width, bandHeight});
        band.setPosition({0.0F, static_cast<float>(i) * height / static_cast<float>(bands)});
        band.setFillColor(blend(top, bottom, t));
        target.draw(band);
    }
}

void cloud(sf::RenderTarget& target, float x, float y, float scale, sf::Color color)
{
    sf::RectangleShape base({110.0F * scale, 23.0F * scale});
    base.setPosition({x, y});
    base.setFillColor(color);
    target.draw(base);
    circle(target, {x + 26.0F * scale, y + 1.0F * scale}, 22.0F * scale, color);
    circle(target, {x + 57.0F * scale, y - 12.0F * scale}, 30.0F * scale, color);
    circle(target, {x + 91.0F * scale, y + 2.0F * scale}, 19.0F * scale, color);
}

void sun(sf::RenderTarget& target, sf::Vector2f center, float radius,
         sf::Color color, float time)
{
    for (int ring = 3; ring > 0; --ring)
    {
        const float extra = static_cast<float>(ring) * 19.0F;
        const std::uint8_t alpha = static_cast<std::uint8_t>(10 + (3 - ring) * 5);
        circle(target, center, radius + extra + std::sin(time * 2.8F) * 4.0F,
               sf::Color(color.r, color.g, color.b, alpha));
    }
    circle(target, center, radius, color);
}

void hill(sf::RenderTarget& target, float x, float y, float width, float height,
          sf::Color color)
{
    polygon(target, {{x, y}, {x + width * 0.18F, y - height * 0.35F},
                     {x + width * 0.43F, y - height}, {x + width * 0.70F, y - height * 0.47F},
                     {x + width, y - height * 0.08F}, {x + width, y + 70.0F},
                     {x, y + 70.0F}}, color);
}

void drawTree(sf::RenderTarget& target, float x, float ground, float scale,
              sf::Color foliage)
{
    sf::RectangleShape trunk({10.0F * scale, 68.0F * scale});
    trunk.setPosition({x, ground - 68.0F * scale});
    trunk.setFillColor(sf::Color(105, 72, 57));
    target.draw(trunk);
    for (const sf::Vector2f offset : {sf::Vector2f(-10.0F, -72.0F),
                                      sf::Vector2f(9.0F, -82.0F),
                                      sf::Vector2f(-2.0F, -102.0F),
                                      sf::Vector2f(19.0F, -62.0F)})
        circle(target, {x + offset.x * scale, ground + offset.y * scale},
               24.0F * scale, foliage);
}

void drawEiffel(sf::RenderTarget& target, float x, float ground, float scale)
{
    const sf::Color iron(233, 112, 78);
    const float top = ground - 236.0F * scale;
    const sf::Vector2f tip(x + 45.0F * scale, top);
    const sf::Vector2f left(x + 2.0F * scale, ground);
    const sf::Vector2f right(x + 88.0F * scale, ground);
    line(target, tip, left, 5.0F * scale, iron);
    line(target, tip, right, 5.0F * scale, iron);
    line(target, {x + 9.0F * scale, ground - 93.0F * scale},
         {x + 81.0F * scale, ground - 93.0F * scale}, 6.0F * scale, iron);
    line(target, {x + 19.0F * scale, ground - 159.0F * scale},
         {x + 71.0F * scale, ground - 159.0F * scale}, 5.0F * scale, iron);
    line(target, {x + 26.0F * scale, ground - 202.0F * scale},
         {x + 64.0F * scale, ground - 202.0F * scale}, 4.0F * scale, iron);
    line(target, {x + 12.0F * scale, ground - 93.0F * scale},
         {x + 78.0F * scale, ground - 159.0F * scale}, 2.5F * scale,
         sf::Color(255, 202, 137));
    line(target, {x + 78.0F * scale, ground - 93.0F * scale},
         {x + 12.0F * scale, ground - 159.0F * scale}, 2.5F * scale,
         sf::Color(255, 202, 137));
    line(target, {x + 23.0F * scale, ground - 159.0F * scale},
         {x + 67.0F * scale, ground - 202.0F * scale}, 2.0F * scale,
         sf::Color(255, 202, 137));
    line(target, {x + 67.0F * scale, ground - 159.0F * scale},
         {x + 23.0F * scale, ground - 202.0F * scale}, 2.0F * scale,
         sf::Color(255, 202, 137));
    sf::RectangleShape spire({3.0F * scale, 28.0F * scale});
    spire.setOrigin({1.5F * scale, 0.0F});
    spire.setPosition(tip);
    spire.setFillColor(sf::Color(208, 78, 64));
    target.draw(spire);
}

void drawPyramid(sf::RenderTarget& target, float x, float ground,
                 float width, float height, sf::Color light, sf::Color shade)
{
    const float peakX = x + width * 0.48F;
    const float peakY = ground - height;
    polygon(target, {{x, ground}, {peakX, peakY}, {x + width, ground}}, light);
    polygon(target, {{peakX, peakY}, {x + width * 0.65F, ground},
                     {x + width, ground}}, shade);

    for (int row = 1; row <= 5; ++row)
    {
        const float t = static_cast<float>(row) / 6.0F;
        const float y = peakY + height * t;
        const float leftX = peakX - (peakX - x) * t;
        const float rightX = peakX + (x + width - peakX) * t;
        line(target, {leftX, y}, {rightX, y}, std::max(1.0F, height * 0.007F),
             sf::Color(255, 214, 146, 100));
    }
}

void drawPalm(sf::RenderTarget& target, float x, float ground, float scale)
{
    line(target, {x, ground}, {x + 5.0F * scale, ground - 105.0F * scale},
         8.0F * scale, sf::Color(115, 79, 52));
    const sf::Vector2f top(x + 5.0F * scale, ground - 105.0F * scale);
    for (int i = 0; i < 7; ++i)
    {
        const float angle = -155.0F + 31.0F * static_cast<float>(i);
        const float radians = angle * Pi / 180.0F;
        const sf::Vector2f tip(top.x + std::cos(radians) * 64.0F * scale,
                               top.y + std::sin(radians) * 41.0F * scale);
        line(target, top, tip, 4.0F * scale, sf::Color(42, 117, 91));
        for (int leaf = 1; leaf < 5; ++leaf)
        {
            const float t = static_cast<float>(leaf) / 5.0F;
            const sf::Vector2f point(top.x + (tip.x - top.x) * t,
                                     top.y + (tip.y - top.y) * t);
            circle(target, point, 3.5F * scale, sf::Color(63, 143, 94));
        }
    }
}

void drawFuji(sf::RenderTarget& target, float x, float ground,
              float width, float height)
{
    const float peakX = x + width * 0.51F;
    const float peakY = ground - height;
    polygon(target, {{x, ground}, {x + width * 0.14F, ground - height * 0.24F},
                     {peakX, peakY}, {x + width * 0.84F, ground - height * 0.19F},
                     {x + width, ground}}, sf::Color(91, 150, 176));
    polygon(target, {{x + width * 0.16F, ground - height * 0.23F},
                     {peakX - width * 0.055F, peakY + height * 0.22F},
                     {peakX, peakY}, {peakX + width * 0.065F, peakY + height * 0.21F},
                     {x + width * 0.86F, ground - height * 0.20F},
                     {x + width * 0.73F, ground - height * 0.27F},
                     {x + width * 0.61F, ground - height * 0.23F},
                     {peakX + width * 0.03F, peakY + height * 0.34F},
                     {peakX - width * 0.08F, peakY + height * 0.32F},
                     {x + width * 0.31F, ground - height * 0.25F}},
            sf::Color(255, 248, 232));
    polygon(target, {{x + width * 0.05F, ground - height * 0.06F},
                     {x + width * 0.20F, ground - height * 0.26F},
                     {x + width * 0.37F, ground - height * 0.19F},
                     {x + width * 0.24F, ground}}, sf::Color(69, 128, 157, 155));
}

void drawTorii(sf::RenderTarget& target, float x, float ground, float scale)
{
    const sf::Color vermilion(197, 55, 48);
    sf::RectangleShape left({10.0F * scale, 126.0F * scale});
    left.setPosition({x, ground - 126.0F * scale});
    left.setFillColor(vermilion);
    target.draw(left);
    sf::RectangleShape right({10.0F * scale, 126.0F * scale});
    right.setPosition({x + 93.0F * scale, ground - 126.0F * scale});
    right.setFillColor(vermilion);
    target.draw(right);
    sf::RectangleShape lintel({136.0F * scale, 13.0F * scale});
    lintel.setPosition({x - 16.0F * scale, ground - 132.0F * scale});
    lintel.setFillColor(vermilion);
    target.draw(lintel);
    sf::RectangleShape beam({108.0F * scale, 8.0F * scale});
    beam.setPosition({x - 4.0F * scale, ground - 106.0F * scale});
    beam.setFillColor(sf::Color(230, 90, 66));
    target.draw(beam);
    sf::RectangleShape plaque({22.0F * scale, 22.0F * scale});
    plaque.setPosition({x + 39.0F * scale, ground - 130.0F * scale});
    plaque.setFillColor(sf::Color(74, 48, 60));
    target.draw(plaque);
}

void sakuraBranch(sf::RenderTarget& target, sf::Vector2f root, float scale,
                  float time)
{
    const sf::Color bark(89, 55, 66);
    const float sway = std::sin(time * 3.6F + root.x * 0.01F) * 6.0F;
    const sf::Vector2f tip(root.x + 124.0F * scale + sway, root.y - 178.0F * scale);
    line(target, root, tip, 12.0F * scale, bark);
    line(target, {root.x + 40.0F * scale, root.y - 55.0F * scale},
         {root.x + 82.0F * scale, root.y - 126.0F * scale}, 6.0F * scale, bark);
    line(target, {root.x + 82.0F * scale, root.y - 126.0F * scale},
         {root.x + 147.0F * scale + sway, root.y - 154.0F * scale}, 5.0F * scale, bark);

    const sf::Color petals(255, 201, 222, 235);
    for (int i = 0; i < 10; ++i)
    {
        const float t = static_cast<float>(i) / 9.0F;
        const float px = root.x + 17.0F * scale + t * 137.0F * scale + sway * t;
        const float py = root.y - 30.0F * scale - t * 146.0F * scale +
                         std::sin(t * 11.0F + time * 3.8F) * 13.0F * scale;
        for (int petal = 0; petal < 4; ++petal)
        {
            const float a = static_cast<float>(petal) * Pi * 0.5F;
            circle(target, {px + std::cos(a) * 9.0F * scale,
                            py + std::sin(a) * 7.0F * scale},
                   8.0F * scale, petals);
        }
        circle(target, {px, py}, 3.4F * scale, sf::Color(244, 166, 129));
    }
}
} // namespace

void Background::draw(sf::RenderTarget& target, float scrollOffset, int levelId) const
{
    const sf::Vector2u size = target.getSize();
    const float width = static_cast<float>(size.x);
    const float height = static_cast<float>(size.y);
    const float time = WorldVisuals::animationTime();
    const float travel = std::fmod(std::max(0.0F, scrollOffset) + time * 18.0F,
                                   width + 420.0F);

    if (levelId == 1)
    {
        gradient(target, width, height, sf::Color(97, 190, 242), sf::Color(211, 236, 249));
        sun(target, {width * 0.83F, height * 0.20F}, 41.0F,
            sf::Color(255, 235, 177), time);
        cloud(target, width * 0.08F - travel * 0.08F - time * 15.0F,
              height * 0.20F + std::sin(time * 0.35F) * 3.0F,
              0.72F, sf::Color(244, 251, 255, 220));
        cloud(target, width * 0.58F - travel * 0.05F - time * 10.0F,
              height * 0.12F + std::sin(time * 0.28F + 1.5F) * 4.0F,
              0.55F, sf::Color(238, 249, 255, 210));

        const float skylineY = height * 0.69F;
        for (int i = 0; i < 13; ++i)
        {
            const float x = std::fmod(static_cast<float>(i) * 116.0F - travel * 0.18F,
                                      width + 140.0F) - 70.0F;
            const float buildingHeight = 66.0F + static_cast<float>((i * 37) % 69);
            sf::RectangleShape tower({78.0F, buildingHeight});
            tower.setPosition({x, skylineY - buildingHeight});
            tower.setFillColor((i % 2 == 0) ? sf::Color(129, 174, 207, 155)
                                            : sf::Color(154, 191, 218, 145));
            target.draw(tower);
            for (int row = 0; row < 3; ++row)
            {
                sf::RectangleShape window({5.0F, 9.0F});
                window.setPosition({x + 15.0F + static_cast<float>(row % 2) * 23.0F,
                                    skylineY - buildingHeight + 18.0F + row * 24.0F});
                window.setFillColor(sf::Color(229, 239, 243, 150));
                target.draw(window);
            }
        }
        hill(target, -80.0F - travel * 0.14F, height * 0.82F,
             width + 180.0F, 95.0F, sf::Color(135, 193, 148));
        const float ground = height - 86.0F;
        hill(target, -travel * 0.23F, height * 0.94F, width + 280.0F,
             82.0F, sf::Color(79, 158, 96));
        for (int i = 0; i < 9; ++i)
        {
            const float x = std::fmod(static_cast<float>(i) * 180.0F - travel * 0.28F,
                                      width + 280.0F) - 90.0F;
            drawTree(target, x, ground, 0.80F + static_cast<float>(i % 3) * 0.12F,
                     i % 2 == 0 ? sf::Color(45, 123, 76) : sf::Color(77, 153, 83));
        }
        drawEiffel(target, width * 0.68F - travel * 0.33F, ground, 1.0F);
        sf::RectangleShape lawn({width, 42.0F});
        lawn.setPosition({0.0F, height - 35.0F});
        lawn.setFillColor(sf::Color(55, 130, 77));
        target.draw(lawn);
    }
    else if (levelId == 2)
    {
        gradient(target, width, height, sf::Color(255, 213, 126), sf::Color(248, 232, 184));
        sun(target, {width * 0.78F, height * 0.19F}, 50.0F,
            sf::Color(255, 241, 187), time);
        cloud(target, width * 0.18F - travel * 0.06F + time * 17.0F,
              height * 0.18F + std::sin(time * 0.22F) * 3.0F,
              0.67F, sf::Color(255, 239, 192, 180));

        const float horizon = height * 0.64F;
        hill(target, -100.0F - travel * 0.11F, horizon + 52.0F,
             width + 260.0F, 160.0F, sf::Color(226, 174, 101));
        const float duneTravel = std::fmod(travel * 0.22F, width + 400.0F);
        polygon(target, {{-100.0F - duneTravel, height * 0.79F},
                         {width * 0.18F - duneTravel, height * 0.62F},
                         {width * 0.45F - duneTravel, height * 0.75F},
                         {width * 0.76F - duneTravel, height * 0.61F},
                         {width + 280.0F - duneTravel, height * 0.77F},
                         {width + 280.0F - duneTravel, height},
                         {-100.0F - duneTravel, height}}, sf::Color(234, 168, 83));
        polygon(target, {{-120.0F + duneTravel * 0.66F, height * 0.89F},
                         {width * 0.22F + duneTravel * 0.66F, height * 0.74F},
                         {width * 0.49F + duneTravel * 0.66F, height * 0.83F},
                         {width * 0.78F + duneTravel * 0.66F, height * 0.70F},
                         {width + 200.0F + duneTravel * 0.66F, height * 0.85F},
                         {width + 200.0F + duneTravel * 0.66F, height},
                         {-120.0F + duneTravel * 0.66F, height}}, sf::Color(208, 130, 63));

        const float ground = height - 82.0F;
        const float pyramidX = width * 0.30F - travel * 0.30F;
        drawPyramid(target, pyramidX - 130.0F, ground, 295.0F, 258.0F,
                    sf::Color(217, 132, 70), sf::Color(174, 91, 58));
        drawPyramid(target, pyramidX + 205.0F, ground, 205.0F, 181.0F,
                    sf::Color(225, 149, 78), sf::Color(181, 99, 59));
        drawPalm(target, width * 0.83F - travel * 0.20F, ground, 0.92F);
        drawPalm(target, width * 0.91F - travel * 0.20F, ground, 0.66F);
        sf::RectangleShape sand({width, 38.0F});
        sand.setPosition({0.0F, height - 32.0F});
        sand.setFillColor(sf::Color(190, 112, 57));
        target.draw(sand);
    }
    else
    {
        gradient(target, width, height, sf::Color(70, 203, 229), sf::Color(191, 239, 236));
        sun(target, {width * 0.69F, height * 0.27F}, 102.0F,
            sf::Color(238, 69, 53), time);
        cloud(target, width * 0.05F - travel * 0.05F - time * 14.0F,
              height * 0.17F + std::sin(time * 0.24F + 2.0F) * 4.0F,
              0.58F, sf::Color(242, 255, 249, 220));
        cloud(target, width * 0.70F - travel * 0.07F - time * 22.0F,
              height * 0.11F + std::sin(time * 0.30F) * 3.0F,
              0.62F, sf::Color(241, 253, 250, 205));

        const float mountainBase = height * 0.82F;
        hill(target, -140.0F - travel * 0.12F, mountainBase + 40.0F,
             width + 320.0F, 132.0F, sf::Color(91, 174, 191));
        drawFuji(target, width * 0.29F - travel * 0.23F, mountainBase,
                 610.0F, 365.0F);

        const float forestY = height - 65.0F;
        for (int i = 0; i < 19; ++i)
        {
            const float x = std::fmod(static_cast<float>(i) * 78.0F - travel * 0.33F,
                                      width + 160.0F) - 80.0F;
            const float treeHeight = 52.0F + static_cast<float>((i * 19) % 45);
            polygon(target, {{x - 21.0F, forestY}, {x, forestY - treeHeight},
                             {x + 22.0F, forestY}},
                    i % 2 == 0 ? sf::Color(40, 111, 121) : sf::Color(38, 125, 128));
        }
        drawTorii(target, width * 0.78F - travel * 0.19F, height - 72.0F, 0.94F);
        sakuraBranch(target, {width * 0.07F - travel * 0.26F, height * 0.68F}, 0.94F, time);
        for (int petal = 0; petal < 18; ++petal)
        {
            const float fall = std::fmod(time * (42.0F + petal * 2.0F) + petal * 61.0F,
                                         height + 90.0F);
            const float drift = std::sin(time * 3.0F + petal * 0.9F) * 28.0F;
            const float x = std::fmod(petal * 83.0F + time * 13.0F + width + drift,
                                      width + 70.0F) - 35.0F;
            circle(target, {x, fall - 45.0F}, 3.0F + static_cast<float>(petal % 3),
                   sf::Color(255, 191, 217, 198));
        }
        sf::RectangleShape foreground({width, 30.0F});
        foreground.setPosition({0.0F, height - 25.0F});
        foreground.setFillColor(sf::Color(43, 121, 119));
        target.draw(foreground);
    }
}

