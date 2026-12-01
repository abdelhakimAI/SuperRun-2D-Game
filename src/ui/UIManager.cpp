#include "UIManager.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <system_error>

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
    if (state == GameState::Playing)
    {
        drawHud(target, runData);
        return;
    }

    if (state != GameState::Paused)
        drawBackground(target);

    switch (state)
    {
        case GameState::Welcome:
            drawCard(target, "SUPERRUN", {
                "A WORLD-SCROLLING PLATFORM RUNNER",
                "OBJECTIVE: Complete three themed worlds and reach each exit.",
                "SPACE / UP   Jump (only while grounded)",
                "DOWN / S     Slide under low obstacles",
                "ESC / P      Pause or resume",
                "Collect coins for 10 points. Stomp enemies from above.",
                "You have 3 lives for the whole run.",
                "PRESS ENTER TO START"
            }, sf::Color(255, 210, 105));
            break;

        case GameState::Playing:
            drawHud(target, runData);
            break;

        case GameState::Paused:
            drawHud(target, runData);
            drawCard(target, "PAUSED", {
                "ENTER / ESC / P   Resume",
                "R   Restart this run",
                "M   Return to the welcome screen"
            }, sf::Color(123, 224, 208));
            break;

        case GameState::LevelComplete:
            drawCard(target, "LEVEL COMPLETE", {
                "Level " + std::to_string(runData.currentLevel) + " finished",
                "Score: " + std::to_string(runData.score),
                "Lives remaining: " + std::to_string(runData.lives),
                "PRESS ENTER TO CONTINUE"
            }, sf::Color(123, 224, 208));
            break;

        case GameState::GameOver:
            drawCard(target, "GAME OVER", {
                "Final score: " + std::to_string(runData.score),
                "ENTER / R   Try again",
                "M   Main menu"
            }, sf::Color(255, 145, 150));
            break;

        case GameState::Victory:
            drawCard(target, "VICTORY!", {
                "You completed all three worlds.",
                "Final score: " + std::to_string(runData.score),
                "Coins collected: " + std::to_string(runData.collectedCoinIds.size()),
                "ENTER / M   Main menu",
                "R   Play again"
            }, sf::Color(255, 210, 105));
            break;
    }
}

void UIManager::drawBackground(sf::RenderTarget& target) const
{
    const auto size = target.getSize();
    sf::RectangleShape background({
        static_cast<float>(size.x),
        static_cast<float>(size.y)
    });
    background.setFillColor(sf::Color(18, 28, 48));
    target.draw(background);

    sf::CircleShape accent(150.0F);
    accent.setPosition({static_cast<float>(size.x) - 230.0F, 70.0F});
    accent.setFillColor(sf::Color(36, 75, 105, 90));
    target.draw(accent);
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
    const float cardWidth = std::min(760.0F, width - 40.0F);
    const float cardHeight = std::min(500.0F, height - 40.0F);
    const sf::Vector2f position((width - cardWidth) / 2.0F,
                                (height - cardHeight) / 2.0F);

    sf::RectangleShape panel({cardWidth, cardHeight});
    panel.setPosition(position);
    panel.setFillColor(sf::Color(24, 39, 62, 248));
    panel.setOutlineThickness(2.0F);
    panel.setOutlineColor(sf::Color(57, 191, 176));
    target.draw(panel);

    drawText(target, title, {position.x + 38.0F, position.y + 30.0F},
             36, titleColor);

    float lineY = position.y + 100.0F;
    for (const auto& line : lines)
    {
        drawText(target, line, {position.x + 40.0F, lineY},
                 16, sf::Color(230, 235, 245));
        lineY += 43.0F;
    }
}

void UIManager::drawHud(sf::RenderTarget& target, const RunData& runData) const
{
    const auto size = target.getSize();
    const float width = static_cast<float>(size.x);
    sf::RectangleShape panel({width - 40.0F, 68.0F});
    panel.setPosition({20.0F, 18.0F});
    panel.setFillColor(sf::Color(24, 39, 62, 218));
    panel.setOutlineThickness(1.5F);
    panel.setOutlineColor(sf::Color(57, 191, 176));
    target.draw(panel);

    drawText(target, "LEVEL " + std::to_string(runData.currentLevel),
             {42.0F, 36.0F}, 22, sf::Color(245, 248, 255));
    drawText(target, "LIVES " + std::to_string(runData.lives),
             {width * 0.42F, 36.0F}, 22, sf::Color(255, 210, 105));
    drawText(target, "SCORE " + std::to_string(runData.score),
             {width * 0.72F, 36.0F}, 22, sf::Color(123, 224, 208));
}
