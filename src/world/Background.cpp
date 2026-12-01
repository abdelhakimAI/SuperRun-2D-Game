#include "Background.h"

#include <cmath>

namespace
{
void drawTriangle(sf::RenderTarget& target,
                  sf::Vector2f a,
                  sf::Vector2f b,
                  sf::Vector2f c,
                  sf::Color color)
{
    sf::ConvexShape triangle;
    triangle.setPointCount(3);
    triangle.setPoint(0, a);
    triangle.setPoint(1, b);
    triangle.setPoint(2, c);
    triangle.setFillColor(color);
    target.draw(triangle);
}

void drawEiffelTower(sf::RenderTarget& target, float x, float baseY)
{
    const sf::Color iron(65, 84, 99);
    drawTriangle(target, {x + 45.0F, baseY - 255.0F},
                 {x + 6.0F, baseY}, {x + 84.0F, baseY}, iron);

    sf::RectangleShape firstArch({66.0F, 8.0F});
    firstArch.setPosition({x + 12.0F, baseY - 104.0F});
    firstArch.setFillColor(sf::Color(87, 107, 119));
    target.draw(firstArch);

    sf::RectangleShape secondArch({48.0F, 7.0F});
    secondArch.setPosition({x + 21.0F, baseY - 174.0F});
    secondArch.setFillColor(sf::Color(87, 107, 119));
    target.draw(secondArch);

    sf::RectangleShape top({12.0F, 36.0F});
    top.setPosition({x + 39.0F, baseY - 290.0F});
    top.setFillColor(iron);
    target.draw(top);
}

void drawPyramid(sf::RenderTarget& target, float x, float baseY, float width, float height)
{
    drawTriangle(target, {x, baseY}, {x + width * 0.52F, baseY - height},
                 {x + width, baseY}, sf::Color(197, 151, 83));
    drawTriangle(target, {x + width * 0.52F, baseY - height},
                 {x + width * 0.72F, baseY}, {x + width, baseY},
                 sf::Color(155, 111, 65));
}

void drawFuji(sf::RenderTarget& target, float x, float baseY, float width, float height)
{
    drawTriangle(target, {x, baseY}, {x + width / 2.0F, baseY - height},
                 {x + width, baseY}, sf::Color(83, 117, 143));
    drawTriangle(target, {x + width * 0.32F, baseY - height * 0.36F},
                 {x + width / 2.0F, baseY - height},
                 {x + width * 0.68F, baseY - height * 0.36F},
                 sf::Color(236, 242, 246));
}
}

void Background::draw(sf::RenderTarget& target, float scrollOffset, int levelId) const
{
    const sf::Vector2u size = target.getSize();
    const float width = static_cast<float>(size.x);
    const float height = static_cast<float>(size.y);

    sf::Color sky(157, 211, 231);
    sf::Color farColor(110, 162, 182);
    sf::Color groundColor(75, 112, 120);

    if (levelId == 2)
    {
        sky = sf::Color(236, 196, 132);
        farColor = sf::Color(194, 151, 94);
        groundColor = sf::Color(155, 111, 65);
    }
    else if (levelId == 3)
    {
        sky = sf::Color(155, 194, 220);
        farColor = sf::Color(105, 143, 173);
        groundColor = sf::Color(104, 132, 143);
    }

    sf::RectangleShape skyShape({width, height});
    skyShape.setFillColor(sky);
    target.draw(skyShape);

    sf::CircleShape sun(48.0F);
    sun.setPosition({width - 190.0F, 84.0F});
    sun.setFillColor(levelId == 2 ? sf::Color(255, 225, 164) : sf::Color(255, 239, 194));
    target.draw(sun);

    const float parallax = std::fmod(scrollOffset * 0.12F, width + 500.0F);
    sf::ConvexShape distantHill;
    distantHill.setPointCount(4);
    distantHill.setPoint(0, {0.0F, height - 150.0F});
    distantHill.setPoint(1, {width * 0.28F, height - 280.0F});
    distantHill.setPoint(2, {width * 0.62F, height - 165.0F});
    distantHill.setPoint(3, {width, height - 250.0F});
    distantHill.setPosition({-parallax, 0.0F});
    distantHill.setFillColor(farColor);
    target.draw(distantHill);

    const float landmarkBase = height - 95.0F;
    const float landmarkX = width * 0.68F - parallax * 0.42F;
    if (levelId == 1)
    {
        drawEiffelTower(target, landmarkX, landmarkBase);
        for (int index = 0; index < 7; ++index)
        {
            sf::RectangleShape building({52.0F, 78.0F + static_cast<float>(index % 3) * 24.0F});
            building.setPosition({static_cast<float>(index) * 112.0F - parallax * 0.22F,
                                  landmarkBase - building.getSize().y});
            building.setFillColor(sf::Color(111, 139, 150));
            target.draw(building);
        }
    }
    else if (levelId == 2)
    {
        drawPyramid(target, landmarkX - 120.0F, landmarkBase, 270.0F, 210.0F);
        drawPyramid(target, landmarkX + 155.0F, landmarkBase, 190.0F, 145.0F);
        sf::RectangleShape sandLine({width, 26.0F});
        sandLine.setPosition({0.0F, height - 112.0F});
        sandLine.setFillColor(sf::Color(196, 151, 91));
        target.draw(sandLine);
    }
    else
    {
        drawFuji(target, landmarkX - 180.0F, landmarkBase, 520.0F, 300.0F);
        sf::RectangleShape treeTrunk({10.0F, 78.0F});
        treeTrunk.setPosition({width * 0.22F - parallax * 0.2F, landmarkBase - 78.0F});
        treeTrunk.setFillColor(sf::Color(93, 73, 59));
        target.draw(treeTrunk);
        drawTriangle(target,
                     {width * 0.22F - 18.0F - parallax * 0.2F, landmarkBase - 55.0F},
                     {width * 0.22F - parallax * 0.2F, landmarkBase - 125.0F},
                     {width * 0.22F + 20.0F - parallax * 0.2F, landmarkBase - 55.0F},
                     sf::Color(49, 107, 93));
    }

    sf::RectangleShape horizon({width, 95.0F});
    horizon.setPosition({0.0F, height - 95.0F});
    horizon.setFillColor(groundColor);
    target.draw(horizon);
}
