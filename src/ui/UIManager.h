#pragma once

#include "../core/GameState.h"
#include "../core/RunData.h"

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

class UIManager
{
public:
    UIManager();

    void draw(sf::RenderTarget& target, const RunData& runData, GameState state) const;

private:
    void drawBackground(sf::RenderTarget& target) const;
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
    bool fontLoaded_{false};
};
