#include "UIManager.h"

#include "../world/Visuals.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <system_error>

namespace
{
void rounded(sf::RenderTarget& target, sf::Vector2f position,
             sf::Vector2f size, float radius, sf::Color color)
{
    radius = std::clamp(radius, 0.0F, std::min(size.x, size.y) * 0.5F);
    sf::RectangleShape horizontal({size.x - radius * 2.0F, size.y});
    horizontal.setPosition({position.x + radius, position.y});
    horizontal.setFillColor(color);
    target.draw(horizontal);
    sf::RectangleShape vertical({size.x, size.y - radius * 2.0F});
    vertical.setPosition({position.x, position.y + radius});
    vertical.setFillColor(color);
    target.draw(vertical);
    sf::CircleShape corner(radius, 24);
    corner.setFillColor(color);
    corner.setPosition(position);
    target.draw(corner);
    corner.setPosition({position.x + size.x - radius * 2.0F, position.y});
    target.draw(corner);
    corner.setPosition({position.x, position.y + size.y - radius * 2.0F});
    target.draw(corner);
    corner.setPosition({position.x + size.x - radius * 2.0F,
                        position.y + size.y - radius * 2.0F});
    target.draw(corner);
}

void line(sf::RenderTarget& target, sf::Vector2f from, sf::Vector2f to,
          float thickness, sf::Color color)
{
    constexpr float Pi = 3.14159265359F;
    const sf::Vector2f delta = to - from;
    const float length = std::sqrt(delta.x * delta.x + delta.y * delta.y);
    if (length <= 0.5F)
        return;
    sf::RectangleShape shape({thickness, length});
    shape.setOrigin({thickness * 0.5F, 0.0F});
    shape.setPosition(from);
    shape.setRotation(sf::degrees(std::atan2(delta.y, delta.x) * 180.0F / Pi - 90.0F));
    shape.setFillColor(color);
    target.draw(shape);
}

void triangle(sf::RenderTarget& target, std::array<sf::Vector2f, 3> points,
              sf::Color color)
{
    sf::ConvexShape shape;
    shape.setPointCount(points.size());
    for (std::size_t i = 0; i < points.size(); ++i)
        shape.setPoint(i, points[i]);
    shape.setFillColor(color);
    target.draw(shape);
}

void circle(sf::RenderTarget& target, sf::Vector2f center, float radius,
            sf::Color color)
{
    sf::CircleShape shape(radius, 28);
    shape.setOrigin({radius, radius});
    shape.setPosition(center);
    shape.setFillColor(color);
    target.draw(shape);
}

void centerText(sf::RenderTarget& target, const sf::Font& font,
                const std::string& value, float centerX, float y,
                unsigned int size, sf::Color color)
{
    sf::Text text(font, value, size);
    text.setFillColor(color);
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setPosition({centerX - bounds.size.x * 0.5F - bounds.position.x, y});
    target.draw(text);
}

void heart(sf::RenderTarget& target, sf::Vector2f position, float size,
           sf::Color color)
{
    circle(target, {position.x + size * 0.30F, position.y + size * 0.30F},
           size * 0.30F, color);
    circle(target, {position.x + size * 0.70F, position.y + size * 0.30F},
           size * 0.30F, color);
    triangle(target, {{{position.x, position.y + size * 0.38F},
                       {position.x + size, position.y + size * 0.38F},
                       {position.x + size * 0.50F, position.y + size}}}, color);
}

void travelCoin(sf::RenderTarget& target, sf::Vector2f center, float radius)
{
    circle(target, center, radius + 4.0F, sf::Color(255, 216, 96, 48));
    circle(target, center, radius, sf::Color(255, 192, 54));
    circle(target, center, radius * 0.67F, sf::Color(250, 225, 128));
}
} // namespace

UIManager::UIManager()
{
    const std::array<std::filesystem::path, 5> candidates{
        "assets/fonts/SuperRun.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };

    for (const auto& path : candidates)
    {
        std::error_code error;
        if (std::filesystem::exists(path, error) && !error && font_.openFromFile(path))
        {
            fontLoaded_ = true;
            break;
        }
    }
}

void UIManager::draw(sf::RenderTarget& target, const RunData& runData, GameState state) const
{
    if (state == GameState::Welcome)
    {
        drawWelcome(target);
        return;
    }

    if (state == GameState::Playing || state == GameState::Paused)
        drawHud(target, runData);

    if (state == GameState::Playing)
        return;

    if (state == GameState::Paused)
    {
        const float time = WorldVisuals::animationTime();
        const auto size = target.getSize();
        sf::RectangleShape veil({static_cast<float>(size.x), static_cast<float>(size.y)});
        veil.setFillColor(sf::Color(12, 25, 47, 102));
        target.draw(veil);
        drawCard(target, "PAUSED", {
            "Take a breath. Your world is waiting.",
            "ENTER / ESC / P     Resume the run",
            "R     Restart from the beginning",
            "M     Return to your world map"
        }, sf::Color(126, 231, 213));
        for (int i = 0; i < 9; ++i)
        {
            const float x = std::fmod(time * (34.0F + i * 7.0F) + i * 271.0F,
                                      static_cast<float>(size.x));
            circle(target, {x, 105.0F + std::sin(time * 2.7F + i) * 12.0F},
                   2.0F + static_cast<float>(i % 2),
                   sf::Color(147, 236, 225, 165));
        }
        return;
    }

    drawBackground(target, runData.currentLevel);

    switch (state)
    {
        case GameState::Welcome:
            break;

        case GameState::Playing:
            break;

        case GameState::Paused:
            break;

        case GameState::LevelComplete:
            drawCard(target, runData.currentLevel == 3 ? "FINAL STAGE CLEARED" : "WORLD CLEARED", {
                runData.currentLevel == 1 ? "Paris is behind you. The desert calls."
                : runData.currentLevel == 2 ? "The dunes are behind you. Fuji awaits."
                                            : "You crossed every world in the journey.",
                "Score: " + std::to_string(runData.score),
                "Lives remaining: " + std::to_string(runData.lives),
                runData.currentLevel == 3 ? "PRESS ENTER TO CELEBRATE" : "PRESS ENTER TO CONTINUE"
            }, sf::Color(126, 231, 213));
            break;

        case GameState::GameOver:
            drawCard(target, "EVERY RUN HAS A NEXT TIME", {
                "Your journey ended in world " + std::to_string(runData.currentLevel) + ".",
                "Final score: " + std::to_string(runData.score),
                "ENTER / R     Start a fresh journey",
                "M     Return to the world map"
            }, sf::Color(255, 150, 155));
            break;

        case GameState::Victory:
            drawCard(target, "THE WORLD IS YOURS", {
                "Paris. The desert. Mount Fuji. You did it.",
                "Final score: " + std::to_string(runData.score),
                "Coins collected: " + std::to_string(runData.collectedCoinIds.size()),
                "ENTER / M     Return to the world map",
                "R     Begin another world tour"
            }, sf::Color(255, 217, 126));
            break;
    }
}

void UIManager::drawBackground(sf::RenderTarget& target, int levelId) const
{
    const auto size = target.getSize();
    const float width = static_cast<float>(size.x);
    const float height = static_cast<float>(size.y);
    const float time = WorldVisuals::animationTime();

    if (levelId > 0)
    {
        sceneBackground_.draw(target, time * 96.0F, levelId);
        sf::RectangleShape veil({width, height});
        veil.setFillColor(levelId == 2 ? sf::Color(37, 24, 26, 78)
                          : levelId == 3 ? sf::Color(16, 30, 62, 94)
                                         : sf::Color(20, 31, 55, 90));
        target.draw(veil);
    }
    else
    {
        for (int i = 0; i < 32; ++i)
        {
            const float t = static_cast<float>(i) / 31.0F;
            const auto channel = [t](std::uint8_t a, std::uint8_t b)
            {
                return static_cast<std::uint8_t>(static_cast<float>(a) +
                                              (static_cast<float>(b) - a) * t);
            };
            sf::RectangleShape band({width, height / 31.0F + 1.0F});
            band.setPosition({0.0F, static_cast<float>(i) * height / 32.0F});
            band.setFillColor({channel(13, 37), channel(32, 76), channel(62, 109)});
            target.draw(band);
        }
    }

    for (int i = 0; i < 24; ++i)
    {
        const float x = std::fmod(static_cast<float>(i * 137) + time * (24.0F + i % 5 * 9.0F), width);
        const float y = 26.0F + static_cast<float>((i * 79) % 430) +
                        std::sin(time * 2.4F + i) * 8.0F;
        const float sparkle = 0.5F + 0.5F * std::sin(time * 5.0F + i * 1.7F);
        circle(target, {x, y}, 1.3F + static_cast<float>(i % 3) * 0.7F,
               sf::Color(235, 248, 245, static_cast<std::uint8_t>(75.0F + sparkle * 150.0F)));
    }
    const float pulse = 0.5F + 0.5F * std::sin(time * 2.9F);
    circle(target, {width * 0.80F, height * 0.26F}, 112.0F + pulse * 18.0F,
           sf::Color(255, 220, 149, 24));
}

void UIManager::drawWelcome(sf::RenderTarget& target) const
{
    drawBackground(target);
    const auto size = target.getSize();
    const float width = static_cast<float>(size.x);
    const float height = static_cast<float>(size.y);

    if (fontLoaded_)
    {
        centerText(target, font_, "SUPERRUN", width * 0.5F, 31.0F, 46,
                   sf::Color(255, 242, 217));
        centerText(target, font_, "THREE WORLDS. ONE UNFORGETTABLE RUN.",
                   width * 0.5F, 91.0F, 17, sf::Color(155, 221, 226));
    }

    const float side = std::max(30.0F, width * 0.075F);
    const float gap = 20.0F;
    const float cardWidth = (width - 2.0F * side - 2.0F * gap) / 3.0F;
    const float cardHeight = std::min(282.0F, height * 0.42F);
    const float time = WorldVisuals::animationTime();
    const float cardY = 144.0F;
    drawSceneCard(target, sf::FloatRect({side, cardY + std::sin(time * 3.0F) * 4.0F}, {cardWidth, cardHeight}),
                  1, "PARIS RUN", "THE CITY OF LIGHTS");
    drawSceneCard(target, sf::FloatRect({side + cardWidth + gap, cardY + std::sin(time * 3.0F + 1.5F) * 4.0F},
                                        {cardWidth, cardHeight}),
                  2, "DESERT DASH", "ACROSS THE GOLDEN DUNES");
    drawSceneCard(target, sf::FloatRect({side + (cardWidth + gap) * 2.0F, cardY + std::sin(time * 3.0F + 3.0F) * 4.0F},
                                        {cardWidth, cardHeight}),
                  3, "FUJI FINALE", "A JOURNEY TO THE SUMMIT");

    const float buttonWidth = std::min(340.0F, width - 60.0F);
    const float buttonY = cardY + cardHeight + 24.0F + std::sin(time * 3.6F) * 2.0F;
    rounded(target, {(width - buttonWidth) * 0.5F + 2.0F, buttonY + 5.0F},
            {buttonWidth, 54.0F}, 27.0F, sf::Color(0, 0, 0, 58));
    rounded(target, {(width - buttonWidth) * 0.5F, buttonY},
            {buttonWidth, 54.0F}, 27.0F, sf::Color(255, 197, 83));
    rounded(target, {(width - buttonWidth) * 0.5F + 4.0F, buttonY + 4.0F},
            {buttonWidth - 8.0F, 22.0F}, 12.0F, sf::Color(255, 224, 138));
    if (fontLoaded_)
    {
        centerText(target, font_, "PRESS ENTER TO START", width * 0.5F,
                   buttonY + 14.0F, 20, sf::Color(77, 55, 55));
        centerText(target, font_, "SPACE / UP  JUMP     •     DOWN / S  SLIDE     •     ESC / P  PAUSE",
                   width * 0.5F, buttonY + 75.0F, 16,
                   sf::Color(232, 241, 245));
        centerText(target, font_, "Collect coins  •  stomp enemies from above  •  reach the exit",
                   width * 0.5F, buttonY + 105.0F, 14,
                   sf::Color(160, 195, 207));
    }
}

void UIManager::drawSceneCard(sf::RenderTarget& target, sf::FloatRect card,
                              int levelId, const std::string& title,
                              const std::string& subtitle) const
{
    rounded(target, {card.position.x + 3.0F, card.position.y + 7.0F},
            card.size, 18.0F, sf::Color(0, 0, 0, 65));
    rounded(target, card.position, card.size, 18.0F,
            sf::Color(246, 247, 238, 245));

    const float sceneHeight = card.size.y * 0.68F;
    const sf::Vector2f origin(card.position.x + 4.0F, card.position.y + 4.0F);
    const float sceneWidth = card.size.x - 8.0F;
    if (levelId == 1)
    {
        sf::RectangleShape sky({sceneWidth, sceneHeight});
        sky.setPosition(origin);
        sky.setFillColor(sf::Color(116, 204, 246));
        target.draw(sky);
        circle(target, {origin.x + sceneWidth * 0.82F, origin.y + sceneHeight * 0.24F},
               sceneHeight * 0.10F, sf::Color(255, 241, 192));
        triangle(target, {{{origin.x, origin.y + sceneHeight * 0.83F},
                           {origin.x + sceneWidth * 0.50F, origin.y + sceneHeight * 0.61F},
                           {origin.x + sceneWidth, origin.y + sceneHeight * 0.86F}}},
                 sf::Color(136, 190, 144));
        const float ground = origin.y + sceneHeight * 0.94F;
        const float towerX = origin.x + sceneWidth * 0.48F;
        line(target, {towerX, origin.y + sceneHeight * 0.17F},
             {towerX - sceneWidth * 0.14F, ground}, 4.0F, sf::Color(218, 95, 73));
        line(target, {towerX, origin.y + sceneHeight * 0.17F},
             {towerX + sceneWidth * 0.14F, ground}, 4.0F, sf::Color(218, 95, 73));
        line(target, {towerX - sceneWidth * 0.10F, origin.y + sceneHeight * 0.66F},
             {towerX + sceneWidth * 0.10F, origin.y + sceneHeight * 0.66F},
             4.0F, sf::Color(218, 95, 73));
        line(target, {towerX - sceneWidth * 0.07F, origin.y + sceneHeight * 0.43F},
             {towerX + sceneWidth * 0.07F, origin.y + sceneHeight * 0.43F},
             3.0F, sf::Color(218, 95, 73));
        sf::RectangleShape lawn({sceneWidth, sceneHeight * 0.12F});
        lawn.setPosition({origin.x, origin.y + sceneHeight * 0.88F});
        lawn.setFillColor(sf::Color(79, 157, 88));
        target.draw(lawn);
    }
    else if (levelId == 2)
    {
        sf::RectangleShape sky({sceneWidth, sceneHeight});
        sky.setPosition(origin);
        sky.setFillColor(sf::Color(255, 211, 121));
        target.draw(sky);
        circle(target, {origin.x + sceneWidth * 0.80F, origin.y + sceneHeight * 0.22F},
               sceneHeight * 0.10F, sf::Color(255, 239, 177));
        triangle(target, {{{origin.x, origin.y + sceneHeight * 0.85F},
                           {origin.x + sceneWidth * 0.35F, origin.y + sceneHeight * 0.78F},
                           {origin.x + sceneWidth * 0.72F, origin.y + sceneHeight * 0.89F}}},
                 sf::Color(226, 158, 78));
        const float ground = origin.y + sceneHeight * 0.94F;
        triangle(target, {{{origin.x + sceneWidth * 0.15F, ground},
                           {origin.x + sceneWidth * 0.39F, origin.y + sceneHeight * 0.29F},
                           {origin.x + sceneWidth * 0.65F, ground}}},
                 sf::Color(196, 112, 59));
        triangle(target, {{{origin.x + sceneWidth * 0.39F, origin.y + sceneHeight * 0.29F},
                           {origin.x + sceneWidth * 0.56F, ground},
                           {origin.x + sceneWidth * 0.65F, ground}}},
                 sf::Color(158, 83, 52));
        triangle(target, {{{origin.x + sceneWidth * 0.58F, ground},
                           {origin.x + sceneWidth * 0.75F, origin.y + sceneHeight * 0.48F},
                           {origin.x + sceneWidth * 0.91F, ground}}},
                 sf::Color(214, 133, 66));
        sf::RectangleShape sand({sceneWidth, sceneHeight * 0.12F});
        sand.setPosition({origin.x, origin.y + sceneHeight * 0.88F});
        sand.setFillColor(sf::Color(206, 127, 62));
        target.draw(sand);
    }
    else
    {
        sf::RectangleShape sky({sceneWidth, sceneHeight});
        sky.setPosition(origin);
        sky.setFillColor(sf::Color(77, 211, 229));
        target.draw(sky);
        circle(target, {origin.x + sceneWidth * 0.70F, origin.y + sceneHeight * 0.34F},
               sceneHeight * 0.22F, sf::Color(238, 69, 53));
        triangle(target, {{{origin.x + sceneWidth * 0.12F, origin.y + sceneHeight * 0.89F},
                           {origin.x + sceneWidth * 0.53F, origin.y + sceneHeight * 0.19F},
                           {origin.x + sceneWidth * 0.91F, origin.y + sceneHeight * 0.89F}}},
                 sf::Color(95, 156, 181));
        triangle(target, {{{origin.x + sceneWidth * 0.38F, origin.y + sceneHeight * 0.44F},
                           {origin.x + sceneWidth * 0.53F, origin.y + sceneHeight * 0.19F},
                           {origin.x + sceneWidth * 0.68F, origin.y + sceneHeight * 0.45F}}},
                 sf::Color(255, 249, 235));
        const float toriiX = origin.x + sceneWidth * 0.77F;
        sf::RectangleShape pillar({5.0F, sceneHeight * 0.36F});
        pillar.setPosition({toriiX, origin.y + sceneHeight * 0.52F});
        pillar.setFillColor(sf::Color(191, 53, 45));
        target.draw(pillar);
        pillar.setPosition({toriiX + sceneWidth * 0.11F, origin.y + sceneHeight * 0.52F});
        target.draw(pillar);
        sf::RectangleShape lintel({sceneWidth * 0.19F, 6.0F});
        lintel.setPosition({toriiX - sceneWidth * 0.04F, origin.y + sceneHeight * 0.49F});
        lintel.setFillColor(sf::Color(191, 53, 45));
        target.draw(lintel);
        sf::RectangleShape forest({sceneWidth, sceneHeight * 0.12F});
        forest.setPosition({origin.x, origin.y + sceneHeight * 0.88F});
        forest.setFillColor(sf::Color(38, 114, 112));
        target.draw(forest);
        for (int i = 0; i < 5; ++i)
            circle(target, {origin.x + sceneWidth * (0.12F + i * 0.045F),
                            origin.y + sceneHeight * (0.34F + (i % 2) * 0.07F)},
                   5.0F, sf::Color(255, 201, 222));
    }

    const float footerY = card.position.y + sceneHeight + 5.0F;
    sf::RectangleShape footer({sceneWidth, card.size.y - sceneHeight - 9.0F});
    footer.setPosition({origin.x, footerY});
    footer.setFillColor(sf::Color(251, 249, 239));
    target.draw(footer);
    drawText(target, title, {card.position.x + 20.0F, footerY + 11.0F},
             21, sf::Color(41, 58, 76));
    drawText(target, subtitle, {card.position.x + 20.0F, footerY + 42.0F},
             12, sf::Color(104, 125, 139));
}

void UIManager::drawText(sf::RenderTarget& target,
                         const std::string& value,
                         sf::Vector2f position,
                         unsigned int characterSize,
                         sf::Color color) const
{
    if (!fontLoaded_)
        return;

    sf::Text text(font_, value, characterSize);
    text.setPosition(position);
    text.setFillColor(color);
    target.draw(text);
}

void UIManager::drawCard(sf::RenderTarget& target,
                         const std::string& title,
                         const std::vector<std::string>& lines,
                         sf::Color titleColor) const
{
    const auto size = target.getSize();
    const float width = static_cast<float>(size.x);
    const float height = static_cast<float>(size.y);
    const float cardWidth = std::min(700.0F, width - 40.0F);
    const float lineHeight = 39.0F;
    const float cardHeight = std::min(height - 50.0F,
                                      126.0F + lineHeight * static_cast<float>(lines.size()));
    const float time = WorldVisuals::animationTime();
    const float bob = std::sin(time * 3.3F) * 4.0F;
    const float pulse = 0.5F + 0.5F * std::sin(time * 5.4F);
    const sf::Vector2f position((width - cardWidth) * 0.5F,
                                (height - cardHeight) * 0.5F + bob);

    rounded(target, {position.x + 4.0F, position.y + 9.0F},
            {cardWidth, cardHeight}, 24.0F, sf::Color(0, 0, 0, 92));
    rounded(target, position, {cardWidth, cardHeight}, 24.0F,
            sf::Color(18, 35, 59, 244));
    rounded(target, {position.x + 5.0F, position.y + 5.0F},
            {cardWidth - 10.0F, cardHeight - 10.0F}, 20.0F,
            sf::Color(0, 0, 0, 0));
    rounded(target, {position.x + 15.0F, position.y + 13.0F},
            {cardWidth - 30.0F, 5.0F}, 2.5F, titleColor);
    const float shimmerX = position.x + 20.0F +
        std::fmod(time * 250.0F, std::max(1.0F, cardWidth - 90.0F));
    rounded(target, {shimmerX, position.y + 12.0F}, {72.0F, 7.0F}, 3.5F,
            sf::Color(255, 255, 255, static_cast<std::uint8_t>(55.0F + pulse * 90.0F)));
    drawText(target, title, {position.x + 38.0F, position.y + 36.0F},
             31, sf::Color(0, 0, 0, 95));
    drawText(target, title, {position.x + 36.0F, position.y + 34.0F},
             31, titleColor);

    float y = position.y + 94.0F;
    for (std::size_t i = 0; i < lines.size(); ++i)
    {
        const float beat = 0.5F + 0.5F * std::sin(time * 6.0F - static_cast<float>(i) * 0.7F);
        circle(target, {position.x + 39.0F, y + 12.0F}, 3.0F + beat * 1.2F,
               i + 1 == lines.size() ? titleColor : sf::Color(126, 231, 213));
        drawText(target, lines[i], {position.x + 55.0F, y},
                 16, sf::Color(229, 239, 244));
        y += lineHeight;
    }
}

void UIManager::drawHud(sf::RenderTarget& target, const RunData& runData) const
{
    const auto size = target.getSize();
    const float width = static_cast<float>(size.x);
    const float time = WorldVisuals::animationTime();
    const float scale = std::min(1.0F, width / 940.0F);
    const float left = 24.0F;
    const float top = 22.0F;
    const float height = 58.0F;
    const sf::Color panel(22, 42, 64, 222);
    const sf::Color stroke(255, 255, 255, 44);

    const auto pill = [&](sf::FloatRect rect)
    {
        rounded(target, {rect.position.x + 2.0F, rect.position.y + 4.0F},
                rect.size, rect.size.y * 0.5F, sf::Color(8, 20, 36, 75));
        rounded(target, rect.position, rect.size, rect.size.y * 0.5F, panel);
        rounded(target, {rect.position.x + 8.0F, rect.position.y + 5.0F},
                {rect.size.x - 16.0F, 2.0F}, 1.0F, stroke);
    };

    const float levelWidth = 185.0F * scale;
    const float livesWidth = 216.0F * scale;
    const float scoreWidth = 202.0F * scale;
    const float pauseSize = 55.0F * scale;
    pill(sf::FloatRect({left, top}, {levelWidth, height}));
    pill(sf::FloatRect({left + levelWidth + 12.0F, top}, {livesWidth, height}));
    pill(sf::FloatRect({width - left - scoreWidth - pauseSize - 12.0F, top},
                       {scoreWidth, height}));

    const sf::FloatRect levelBadge({left + 8.0F, top + 8.0F},
                                   {height - 16.0F, height - 16.0F});
    rounded(target, levelBadge.position, levelBadge.size, 16.0F,
            runData.currentLevel == 1 ? sf::Color(237, 128, 92)
            : runData.currentLevel == 2 ? sf::Color(220, 153, 68)
                                        : sf::Color(83, 169, 187));
    if (fontLoaded_)
    {
        sf::Text stage(font_, std::to_string(runData.currentLevel), 23);
        stage.setFillColor(sf::Color(255, 250, 234));
        const sf::FloatRect bounds = stage.getLocalBounds();
        stage.setPosition({levelBadge.position.x + (levelBadge.size.x - bounds.size.x) * 0.5F,
                           levelBadge.position.y + 8.0F});
        target.draw(stage);
        drawText(target, runData.currentLevel == 1 ? "PARIS"
                               : runData.currentLevel == 2 ? "EGYPT" : "JAPAN",
                 {left + 66.0F * scale, top + 17.0F}, 16,
                 sf::Color(249, 250, 245));
        drawText(target, "WORLD " + std::to_string(runData.currentLevel),
                 {left + 66.0F * scale, top + 36.0F}, 10,
                 sf::Color(160, 194, 206));
    }

    const float lifeStart = left + levelWidth + 25.0F;
    if (fontLoaded_)
        drawText(target, "LIVES", {lifeStart, top + 18.0F}, 12,
                 sf::Color(183, 204, 215));
    for (int i = 0; i < 3; ++i)
    {
        const sf::Color color = i < runData.lives ? sf::Color(248, 105, 123)
                                                  : sf::Color(102, 116, 133, 140);
        heart(target, {lifeStart + 55.0F + i * 36.0F, top + 17.0F},
              22.0F, color);
    }

    const float scoreX = width - left - scoreWidth - pauseSize - 12.0F;
    travelCoin(target, {scoreX + 27.0F, top + height * 0.52F}, 11.0F);
    if (fontLoaded_)
    {
        drawText(target, std::to_string(runData.score),
                 {scoreX + 51.0F, top + 12.0F}, 22,
                 sf::Color(255, 242, 199));
        drawText(target, "POINTS", {scoreX + 52.0F, top + 35.0F}, 10,
                 sf::Color(164, 196, 204));
    }

    const float pauseX = width - left - pauseSize;
    rounded(target, {pauseX + 2.0F, top + 4.0F}, {pauseSize, height},
            height * 0.5F, sf::Color(8, 20, 36, 75));
    rounded(target, {pauseX, top}, {pauseSize, height},
            height * 0.5F, sf::Color(22, 42, 64, 222));
    const float barHeight = 20.0F + std::sin(time * 2.0F) * 1.0F;
    rounded(target, {pauseX + 21.0F, top + 19.0F}, {5.0F, barHeight},
            2.0F, sf::Color(246, 248, 240));
    rounded(target, {pauseX + 30.0F, top + 19.0F}, {5.0F, barHeight},
            2.0F, sf::Color(246, 248, 240));
}

