#pragma once

#include "../core/GameState.h"
#include "../core/RunData.h"
#include "../world/Background.h"

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

class UIManager
{
public:
    UIManager();

    void draw(sf::RenderTarget& target, const RunData& runData, GameState state,
              int selectedLevel = 1) const;
    bool welcomePlayHit(sf::Vector2i position, sf::Vector2u windowSize) const;
    bool welcomeQuitHit(sf::Vector2i position, sf::Vector2u windowSize) const;
    int levelSelectHit(sf::Vector2i position, sf::Vector2u windowSize) const;
    int resultButtonAt(sf::Vector2i position, sf::Vector2u windowSize) const;

private:
    void drawBackground(sf::RenderTarget& target, int levelId = 0) const;
    void drawResultBackground(sf::RenderTarget& target) const;
    void drawWelcome(sf::RenderTarget& target) const;
    void drawLevelSelect(sf::RenderTarget& target, int selectedLevel) const;
    void drawResult(sf::RenderTarget& target,
                    const RunData& runData,
                    GameState state) const;
    void drawSceneCard(sf::RenderTarget& target,
                       sf::FloatRect card,
                       int levelId,
                       const std::string& title,
                       const std::string& subtitle) const;
    void drawText(sf::RenderTarget& target,
                  const std::string& value,
                  sf::Vector2f position,
                  unsigned int characterSize,
                  sf::Color color) const;
    void drawCard(sf::RenderTarget& target,
                  const std::string& title,
                  const std::vector<std::string>& lines,
                  sf::Color titleColor) const;
    void drawHud(sf::RenderTarget& target, const RunData& runData) const;

    sf::Font font_;
    Background sceneBackground_;
    bool fontLoaded_{false};
};
