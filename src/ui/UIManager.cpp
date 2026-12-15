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
    const sf::String unicode = sf::String::fromUtf8(value.begin(), value.end());
    sf::Text text(font, unicode, size);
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
    const std::array<std::filesystem::path, 7> candidates{
        "assets/fonts/SuperRun.ttf",
        "C:/Windows/Fonts/segoeuib.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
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

void UIManager::draw(sf::RenderTarget& target, const RunData& runData, GameState state,
                     int selectedLevel) const
{
    if (state == GameState::Welcome)
    {
        drawWelcome(target);
        return;
    }

    if (state == GameState::LevelSelect)
    {
        drawLevelSelect(target, selectedLevel);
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
        drawCard(target, "PAUSE", {
            "Le monde attend ton retour.",
            "ENTRÉE / ÉCHAP / P     Reprendre",
            "R     Recommencer la partie",
            "M     Retour à l'accueil"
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

    const bool resultScreen = state == GameState::LevelComplete ||
                              state == GameState::GameOver ||
                              state == GameState::Victory;
    if (resultScreen)
        drawResultBackground(target);
    else
        drawBackground(target, runData.currentLevel);

    switch (state)
    {
        case GameState::Welcome:
            break;

        case GameState::LevelSelect:
            break;

        case GameState::Playing:
            break;

        case GameState::Paused:
            break;

        case GameState::LevelComplete:
        case GameState::GameOver:
        case GameState::Victory:
            drawResult(target, runData, state);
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

void UIManager::drawResultBackground(sf::RenderTarget& target) const
{
    const auto size = target.getSize();
    const float width = static_cast<float>(size.x);
    const float height = static_cast<float>(size.y);
    const float panelWidth = width / 3.0F;
    const std::array<int, 3> levels{1, 2, 3};
    // Center each crop on its landmark so all three places read clearly
    // behind the shared results panel.
    const std::array<float, 3> sceneFocus{0.67F, 0.30F, 0.70F};
    const sf::View previousView = target.getView();
    const float drift = WorldVisuals::animationTime() * 26.0F;

    for (std::size_t i = 0; i < levels.size(); ++i)
    {
        const float left = std::clamp(sceneFocus[i] * width - panelWidth * 0.5F,
                                      0.0F, width - panelWidth);
        sf::View sceneView(sf::FloatRect({left, 0.0F}, {panelWidth, height}));
        sceneView.setViewport(sf::FloatRect({static_cast<float>(i) / 3.0F, 0.0F},
                                            {1.0F / 3.0F, 1.0F}));
        target.setView(sceneView);
        sceneBackground_.draw(target, drift, levels[i]);
    }

    target.setView(previousView);
    sf::RectangleShape veil({width, height});
    veil.setFillColor(sf::Color(9, 18, 37, 46));
    target.draw(veil);
}

void UIManager::drawWelcome(sf::RenderTarget& target) const
{
    drawBackground(target);
    const auto size = target.getSize();
    const float width = static_cast<float>(size.x);
    const float height = static_cast<float>(size.y);
    const float scale = std::min(width / 1280.0F, height / 720.0F);
    const float time = WorldVisuals::animationTime();
    const float islandX = width * 0.12F + std::sin(time) * 12.0F * scale;
    const float islandY = height * 0.23F + std::sin(time * 1.5F) * 8.0F * scale;
    rounded(target, {islandX - 58.0F * scale, islandY - 24.0F * scale},
            {116.0F * scale, 35.0F * scale}, 10.0F * scale, sf::Color(52, 137, 220));
    triangle(target, {{{islandX - 50.0F * scale, islandY + 8.0F * scale},
                       {islandX + 50.0F * scale, islandY + 8.0F * scale},
                       {islandX, islandY + 67.0F * scale}}}, sf::Color(123, 91, 72));
    for (int i = 0; i < 16; ++i)
    {
        const float x = std::fmod(i * 113.0F + time * (21.0F + i % 4 * 8.0F), width);
        const float y = height * (0.12F + (i % 5) * 0.105F) + std::sin(time * 2.0F + i) * 8.0F * scale;
        const sf::Color cloud(225, 247, 255, 218);
        circle(target, {x, y}, 13.0F * scale, cloud);
        circle(target, {x + 15.0F * scale, y - 5.0F * scale}, 17.0F * scale, cloud);
        circle(target, {x + 32.0F * scale, y}, 12.0F * scale, cloud);
    }

    // A small fairytale castle gives the title screen a playful pixel-world frame.
    const float cx = width * 0.93F, cy = height * 0.58F;
    sf::RectangleShape castle({118.0F * scale, 88.0F * scale});
    castle.setPosition({cx - 59.0F * scale, cy - 72.0F * scale});
    castle.setFillColor(sf::Color(221, 226, 220));
    target.draw(castle);
    sf::RectangleShape wall({146.0F * scale, 18.0F * scale});
    wall.setPosition({cx - 73.0F * scale, cy + 2.0F * scale});
    wall.setFillColor(sf::Color(171, 200, 215));
    target.draw(wall);
    for (int i = -1; i <= 1; ++i)
    {
        triangle(target, {{{cx + i * 44.0F * scale - 24.0F * scale, cy - 71.0F * scale},
                           {cx + i * 44.0F * scale, cy - 112.0F * scale},
                           {cx + i * 44.0F * scale + 24.0F * scale, cy - 71.0F * scale}}},
                 sf::Color(206, 65, 81));
    }

    const sf::Vector2f panel(width * 0.32F, height * 0.07F);
    const sf::Vector2f panelSize(width * 0.64F, height * 0.80F);
    rounded(target, {panel.x - 8.0F * scale, panel.y + 9.0F * scale},
            {panelSize.x + 16.0F * scale, panelSize.y + 8.0F * scale},
            25.0F * scale, sf::Color(5, 26, 76, 205));
    rounded(target, panel, panelSize, 24.0F * scale, sf::Color(5, 57, 128, 248));
    rounded(target, {panel.x + 7.0F * scale, panel.y + 7.0F * scale},
            {panelSize.x - 14.0F * scale, panelSize.y - 14.0F * scale},
            19.0F * scale, sf::Color(12, 89, 167));
    rounded(target, {panel.x + 14.0F * scale, panel.y + 13.0F * scale},
            {panelSize.x - 28.0F * scale, 4.0F * scale}, 2.0F * scale,
            sf::Color(112, 222, 255));

    if (fontLoaded_)
    {
        centerText(target, font_, "SUPERRUN", width * 0.64F + 2.0F * scale,
                   panel.y + 24.0F * scale, static_cast<unsigned int>(69.0F * scale),
                   sf::Color(62, 36, 24));
        centerText(target, font_, "SUPERRUN", width * 0.64F,
                   panel.y + 18.0F * scale, static_cast<unsigned int>(69.0F * scale),
                   sf::Color(255, 189, 35));
        centerText(target, font_, "UNE AVENTURE 2D", width * 0.64F,
                   panel.y + 105.0F * scale, static_cast<unsigned int>(21.0F * scale),
                   sf::Color(243, 248, 255));
    }

    const float buttonWidth = panelSize.x * 0.65F;
    const float buttonX = panel.x + (panelSize.x - buttonWidth) * 0.5F;
    const float buttonHeight = 68.0F * scale;
    const auto drawMenuButton = [&](float y, sf::Color fill, sf::Color trim, const std::string& label)
    {
        rounded(target, {buttonX + 3.0F * scale, y + 7.0F * scale},
                {buttonWidth, buttonHeight}, 13.0F * scale, sf::Color(0, 15, 41, 190));
        rounded(target, {buttonX, y}, {buttonWidth, buttonHeight}, 13.0F * scale, trim);
        rounded(target, {buttonX + 4.0F * scale, y + 4.0F * scale},
                {buttonWidth - 8.0F * scale, buttonHeight - 8.0F * scale},
                10.0F * scale, fill);
        rounded(target, {buttonX + 12.0F * scale, y + 7.0F * scale},
                {buttonWidth - 24.0F * scale, 4.0F * scale}, 2.0F * scale,
                sf::Color(255, 255, 255, 100));
        if (fontLoaded_)
            centerText(target, font_, label, width * 0.64F, y + 13.0F * scale,
                       static_cast<unsigned int>(30.0F * scale), sf::Color::White);
    };
    drawMenuButton(panel.y + 250.0F * scale + std::sin(time * 4.0F) * 2.0F * scale,
                   sf::Color(39, 207, 62), sf::Color(173, 255, 144), "JOUER");
    drawMenuButton(panel.y + 365.0F * scale, sf::Color(225, 31, 54),
                   sf::Color(255, 143, 144), "QUITTER");

    const float groundY = height * 0.88F;
    sf::RectangleShape ground({width, height * 0.12F});
    ground.setPosition({0.0F, groundY});
    ground.setFillColor(sf::Color(42, 151, 76));
    target.draw(ground);
    sf::RectangleShape grass({width, 11.0F * scale});
    grass.setPosition({0.0F, groundY});
    grass.setFillColor(sf::Color(111, 228, 94));
    target.draw(grass);
    WorldVisuals::drawRunner(target, {width * 0.15F, groundY - 151.0F * scale},
                             112.0F * scale, 151.0F * scale, true, false, false, false, true);

    rounded(target, {width * 0.18F, height * 0.925F}, {width * 0.64F, 46.0F * scale},
            9.0F * scale, sf::Color(4, 53, 125, 239));
    rounded(target, {width * 0.18F + 4.0F * scale, height * 0.925F + 4.0F * scale},
            {width * 0.64F - 8.0F * scale, 3.0F * scale}, 1.5F * scale,
            sf::Color(112, 224, 255));
    if (fontLoaded_)
        centerText(target, font_, "ESPACE : SAUTER    •    BAS : GLISSER    •    ÉCHAP : PAUSE",
                   width * 0.50F, height * 0.94F,
                   static_cast<unsigned int>(15.0F * scale), sf::Color(244, 249, 255));
}

void UIManager::drawLevelSelect(sf::RenderTarget& target, int selectedLevel) const
{
    drawBackground(target, 1);
    const auto size = target.getSize();
    const float width = static_cast<float>(size.x), height = static_cast<float>(size.y);
    const float scale = std::min(width / 1280.0F, height / 720.0F);
    const float time = WorldVisuals::animationTime();
    sf::RectangleShape veil({width, height});
    veil.setFillColor(sf::Color(4, 25, 66, 184));
    target.draw(veil);
    for (int i = 0; i < 12; ++i)
    {
        const float x = std::fmod(i * 127.0F + time * (17.0F + i % 3 * 8.0F), width);
        const float y = height * (0.15F + (i % 4) * 0.15F) + std::sin(time * 2.5F + i) * 6.0F * scale;
        circle(target, {x, y}, (2.5F + i % 3) * scale, sf::Color(116, 212, 255, 130));
    }
    {
        if (fontLoaded_)
            centerText(target, font_, "CHOISIS TON NIVEAU", width * 0.5F,
                       height * 0.075F, static_cast<unsigned int>(40.0F * scale),
                       sf::Color(255, 191, 43));
        rounded(target, {width * 0.17F, height * 0.16F}, {width * 0.16F, 4.0F * scale}, 2.0F * scale,
                sf::Color(255, 187, 41));
        rounded(target, {width * 0.67F, height * 0.16F}, {width * 0.16F, 4.0F * scale}, 2.0F * scale,
                sf::Color(255, 187, 41));
        if (fontLoaded_)
            centerText(target, font_, "Choisis ton prochain défi", width * 0.5F,
                       height * 0.195F, static_cast<unsigned int>(17.0F * scale),
                       sf::Color(211, 229, 255));
    }
    const float gap = width * 0.025F, cardWidth = width * 0.27F, cardHeight = height * 0.40F;
    const float startX = (width - cardWidth * 3.0F - gap * 2.0F) * 0.5F, cardY = height * 0.30F;
    const std::array<const char*, 3> titles{"NIVEAU 1", "NIVEAU 2", "NIVEAU 3"};
    const std::array<const char*, 3> subtitles{"PARIS", "DÉSERT", "FUJI"};
    const std::array<const char*, 3> difficulties{"FACILE", "MOYEN", "DIFFICILE"};
    const std::array<sf::Color, 3> difficultyColors{
        sf::Color(40, 195, 100), sf::Color(243, 154, 43), sf::Color(220, 62, 74)};
    for (int level = 1; level <= 3; ++level)
    {
        const float x = startX + (level - 1) * (cardWidth + gap);
        const float bob = std::sin(time * 2.6F + level * 0.8F) * 3.0F * scale;
        const sf::FloatRect card({x, cardY + bob}, {cardWidth, cardHeight});
        if (level == selectedLevel)
            rounded(target, {card.position.x - 5.0F * scale, card.position.y - 5.0F * scale},
                    {card.size.x + 10.0F * scale, card.size.y + 10.0F * scale},
                    13.0F * scale, sf::Color(102, 218, 255));
        drawSceneCard(target, card, level, titles[level - 1], subtitles[level - 1]);
        const float tagWidth = card.size.x * 0.46F;
        const float tagY = card.position.y + card.size.y - 31.0F * scale;
        rounded(target, {card.position.x + (card.size.x - tagWidth) * 0.5F, tagY},
                {tagWidth, 23.0F * scale}, 5.0F * scale, difficultyColors[level - 1]);
        if (fontLoaded_)
            centerText(target, font_, difficulties[level - 1],
                       card.position.x + card.size.x * 0.5F,
                       tagY + 4.0F * scale,
                       static_cast<unsigned int>(13.0F * scale), sf::Color::White);
    }
    const float bw = width * 0.23F, by = height * 0.82F;
    rounded(target, {width * 0.5F - bw * 0.5F + 3.0F * scale, by + 5.0F * scale},
            {bw, 58.0F * scale}, 10.0F * scale, sf::Color(0, 15, 42, 190));
    rounded(target, {width * 0.5F - bw * 0.5F, by}, {bw, 58.0F * scale},
            10.0F * scale, sf::Color(56, 137, 228));
    {
        if (fontLoaded_)
            centerText(target, font_, "RETOUR", width * 0.5F, by + 14.0F * scale,
                       static_cast<unsigned int>(21.0F * scale), sf::Color::White);
        if (fontLoaded_)
        {
        centerText(target, font_, "←  →  CHOISIR     •     ENTRÉE  JOUER     •     ÉCHAP  RETOUR",
                   width * 0.5F, height * 0.925F, static_cast<unsigned int>(15.0F * scale),
                   sf::Color(218, 234, 255));
        }
    }
}

void UIManager::drawResult(sf::RenderTarget& target,
                           const RunData& runData,
                           GameState state) const
{
    const auto size = target.getSize();
    const float width = static_cast<float>(size.x);
    const float height = static_cast<float>(size.y);
    const float scale = std::min(width / 1280.0F, height / 720.0F);
    const bool lost = state == GameState::GameOver;
    const bool victory = state == GameState::Victory;
    const std::string title = lost ? "PARTIE TERMINÉE"
                              : victory ? "VICTOIRE !"
                                        : "NIVEAU TERMINÉ";
    const std::string subtitle = lost ? "Une dernière pause, puis un nouveau départ !"
                                 : victory ? "Paris, le désert et le mont Fuji : bravo !"
                                           : runData.currentLevel == 1
                                                 ? "Le désert t'attend pour la suite !"
                                                 : "Fuji t'appelle pour la dernière étape !";

    const sf::Vector2f panelPosition(width * 0.16F, height * 0.13F);
    const sf::Vector2f panelSize(width * 0.68F, height * 0.72F);
    rounded(target, {panelPosition.x + 5.0F * scale, panelPosition.y + 9.0F * scale},
            panelSize, 28.0F * scale, sf::Color(1, 12, 29, 178));
    rounded(target, {panelPosition.x - 3.0F * scale, panelPosition.y - 3.0F * scale},
            {panelSize.x + 6.0F * scale, panelSize.y + 6.0F * scale},
            30.0F * scale, sf::Color(117, 151, 174, 220));
    rounded(target, panelPosition, panelSize, 26.0F * scale,
            sf::Color(14, 32, 53, 230));
    rounded(target, {panelPosition.x + 12.0F * scale,
                     panelPosition.y + 12.0F * scale},
            {panelSize.x - 24.0F * scale, 5.0F * scale}, 2.5F * scale,
            sf::Color(255, 119, 145));

    if (fontLoaded_)
    {
        centerText(target, font_, title, width * 0.50F,
                   panelPosition.y + 47.0F * scale,
                   static_cast<unsigned int>(40.0F * scale), sf::Color(255, 142, 160));
        centerText(target, font_, subtitle,
                   width * 0.50F, panelPosition.y + 117.0F * scale,
                   static_cast<unsigned int>(17.0F * scale), sf::Color(204, 222, 239));
    }

    const float cardMargin = panelSize.x * 0.045F;
    const float statGap = panelSize.x * 0.027F;
    const float statWidth = (panelSize.x - 2.0F * cardMargin - 2.0F * statGap) / 3.0F;
    const float statsY = panelPosition.y + panelSize.y * 0.315F;
    const float statHeight = panelSize.y * 0.34F;
    const std::array<std::string, 3> labels{"SCORE FINAL", "NIVEAU ATTEINT", "PIÈCES RÉCOLTÉES"};
    const std::array<std::string, 3> values{
        std::to_string(runData.score),
        std::to_string(runData.currentLevel),
        std::to_string(runData.collectedCoinIds.size())};
    const std::array<sf::Color, 3> accents{
        sf::Color(84, 215, 190), sf::Color(241, 193, 98), sf::Color(232, 113, 101)};

    for (std::size_t i = 0; i < labels.size(); ++i)
    {
        const float x = panelPosition.x + cardMargin + i * (statWidth + statGap);
        rounded(target, {x, statsY}, {statWidth, statHeight}, 15.0F * scale,
                accents[i]);
        rounded(target, {x + 3.0F * scale, statsY + 3.0F * scale},
                {statWidth - 6.0F * scale, statHeight - 6.0F * scale},
                13.0F * scale, sf::Color(25, 46, 65, 242));
        rounded(target, {x + 2.0F * scale, statsY + statHeight * 0.22F},
                {statWidth - 4.0F * scale, 7.0F * scale}, 3.5F * scale, accents[i]);
        const float iconX = x + statWidth * 0.5F;
        const float iconY = statsY + 48.0F * scale;
        if (i == 0)
        {
            circle(target, {iconX, iconY}, 17.0F * scale,
                   sf::Color(accents[i].r, accents[i].g, accents[i].b, 35));
            rounded(target, {iconX - 7.0F * scale, iconY - 10.0F * scale},
                    {14.0F * scale, 16.0F * scale}, 4.0F * scale, accents[i]);
            rounded(target, {iconX - 10.0F * scale, iconY + 5.0F * scale},
                    {20.0F * scale, 3.0F * scale}, 1.5F * scale, accents[i]);
        }
        else if (i == 1)
        {
            triangle(target, {{{iconX - 23.0F * scale, iconY + 9.0F * scale},
                               {iconX - 1.0F * scale, iconY - 14.0F * scale},
                               {iconX + 19.0F * scale, iconY + 9.0F * scale}}},
                     accents[i]);
            circle(target, {iconX + 16.0F * scale, iconY + 3.0F * scale},
                   8.0F * scale, sf::Color(255, 220, 132));
        }
        else
        {
            rounded(target, {iconX - 2.0F * scale, iconY - 8.0F * scale},
                    {4.0F * scale, 23.0F * scale}, 1.5F * scale, accents[i]);
            rounded(target, {iconX + 11.0F * scale, iconY - 8.0F * scale},
                    {4.0F * scale, 23.0F * scale}, 1.5F * scale, accents[i]);
            rounded(target, {iconX - 12.0F * scale, iconY - 10.0F * scale},
                    {39.0F * scale, 4.0F * scale}, 2.0F * scale, accents[i]);
            rounded(target, {iconX - 8.0F * scale, iconY - 15.0F * scale},
                    {32.0F * scale, 4.0F * scale}, 2.0F * scale, accents[i]);
        }
        if (fontLoaded_)
        {
            centerText(target, font_, labels[i], x + statWidth * 0.5F,
                       statsY + 94.0F * scale,
                       static_cast<unsigned int>(14.0F * scale), accents[i]);
            centerText(target, font_, values[i], x + statWidth * 0.5F,
                       statsY + 121.0F * scale,
                       static_cast<unsigned int>(37.0F * scale), accents[i]);
        }
    }

    const float buttonGap = panelSize.x * 0.04F;
    const float buttonWidth = panelSize.x * 0.42F;
    const float buttonHeight = panelSize.y * 0.13F;
    const float buttonY = panelPosition.y + panelSize.y * 0.73F;
    const float firstButtonX = panelPosition.x + panelSize.x * 0.05F;
    const auto button = [&](float x, sf::Color color, const std::string& label)
    {
        rounded(target, {x + 2.0F * scale, buttonY + 6.0F * scale},
                {buttonWidth, buttonHeight}, 13.0F * scale,
                sf::Color(0, 10, 28, 165));
        rounded(target, {x, buttonY}, {buttonWidth, buttonHeight},
                13.0F * scale, color);
        rounded(target, {x + 6.0F * scale, buttonY + 5.0F * scale},
                {buttonWidth - 12.0F * scale, 4.0F * scale},
                2.0F * scale, sf::Color(255, 255, 255, 85));
        if (fontLoaded_)
            centerText(target, font_, label, x + buttonWidth * 0.5F,
                       buttonY + 17.0F * scale,
                       static_cast<unsigned int>(20.0F * scale), sf::Color::White);
    };
    button(firstButtonX, sf::Color(34, 185, 135),
           state == GameState::LevelComplete ? "NIVEAU SUIVANT" : "REJOUER");
    button(firstButtonX + buttonWidth + buttonGap,
           sf::Color(58, 117, 218), "MENU PRINCIPAL");

    if (fontLoaded_)
        centerText(target, font_, "Choisis une option pour continuer",
                   panelPosition.x + panelSize.x * 0.5F,
                   panelPosition.y + panelSize.y * 0.91F,
                   static_cast<unsigned int>(14.0F * scale), sf::Color(179, 203, 225));
}

int UIManager::resultButtonAt(sf::Vector2i position, sf::Vector2u windowSize) const
{
    const float x = static_cast<float>(position.x) * 1280.0F /
                    static_cast<float>(windowSize.x);
    const float y = static_cast<float>(position.y) * 720.0F /
                    static_cast<float>(windowSize.y);
    constexpr float panelX = 204.8F;
    constexpr float panelWidth = 870.4F;
    constexpr float panelY = 93.6F;
    constexpr float panelHeight = 518.4F;
    constexpr float buttonWidth = panelWidth * 0.42F;
    constexpr float buttonGap = panelWidth * 0.04F;
    const float firstButtonX = panelX + panelWidth * 0.05F;
    const float buttonY = panelY + panelHeight * 0.73F;
    const float buttonHeight = panelHeight * 0.13F;
    if (y >= buttonY - 4.0F && y <= buttonY + buttonHeight + 4.0F)
    {
        if (x >= firstButtonX - 4.0F && x <= firstButtonX + buttonWidth + 4.0F)
            return 1;
        const float secondButtonX = firstButtonX + buttonWidth + buttonGap;
        if (x >= secondButtonX - 4.0F && x <= secondButtonX + buttonWidth + 4.0F)
            return 2;
    }
    return 0;
}

bool UIManager::welcomePlayHit(sf::Vector2i position, sf::Vector2u windowSize) const
{
    const float x = static_cast<float>(position.x) * 1280.0F / windowSize.x;
    const float y = static_cast<float>(position.y) * 720.0F / windowSize.y;
    return x >= 548.0F && x <= 1090.0F && y >= 296.0F && y <= 373.0F;
}

bool UIManager::welcomeQuitHit(sf::Vector2i position, sf::Vector2u windowSize) const
{
    const float x = static_cast<float>(position.x) * 1280.0F / windowSize.x;
    const float y = static_cast<float>(position.y) * 720.0F / windowSize.y;
    return x >= 548.0F && x <= 1090.0F && y >= 412.0F && y <= 488.0F;
}

int UIManager::levelSelectHit(sf::Vector2i position, sf::Vector2u windowSize) const
{
    const float x = static_cast<float>(position.x) * 1280.0F / windowSize.x;
    const float y = static_cast<float>(position.y) * 720.0F / windowSize.y;
    constexpr float gap = 32.0F, cardWidth = 345.6F;
    const float startX = (1280.0F - cardWidth * 3.0F - gap * 2.0F) * 0.5F;
    if (y >= 210.0F && y <= 510.0F)
    {
        for (int level = 1; level <= 3; ++level)
        {
            const float left = startX + (level - 1) * (cardWidth + gap);
            if (x >= left && x <= left + cardWidth)
                return level;
        }
    }
    if (x >= 492.0F && x <= 788.0F && y >= 590.0F && y <= 655.0F)
        return -1;
    return 0;
}

void UIManager::drawSceneCard(sf::RenderTarget& target, sf::FloatRect card,
                              int levelId, const std::string& title,
                              const std::string& subtitle) const
{
    const float textScale = std::min(1.0F, card.size.x / 320.0F);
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
    if (fontLoaded_)
    {
        centerText(target, font_, title, card.position.x + card.size.x * 0.5F,
                   footerY + 8.0F * textScale,
                   static_cast<unsigned int>(21.0F * textScale), sf::Color(41, 58, 76));
        centerText(target, font_, subtitle, card.position.x + card.size.x * 0.5F,
                   footerY + 40.0F * textScale,
                   static_cast<unsigned int>(12.0F * textScale), sf::Color(72, 93, 112));
    }
}

void UIManager::drawText(sf::RenderTarget& target,
                         const std::string& value,
                         sf::Vector2f position,
                         unsigned int characterSize,
                         sf::Color color) const
{
    if (!fontLoaded_)
        return;

    const sf::String unicode = sf::String::fromUtf8(value.begin(), value.end());
    sf::Text text(font_, unicode, characterSize);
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
                               : runData.currentLevel == 2 ? "DÉSERT" : "FUJI",
                 {left + 66.0F * scale, top + 17.0F}, 16,
                 sf::Color(249, 250, 245));
        drawText(target, "MONDE " + std::to_string(runData.currentLevel),
                 {left + 66.0F * scale, top + 36.0F}, 10,
                 sf::Color(160, 194, 206));
    }

    const float lifeStart = left + levelWidth + 25.0F;
    if (fontLoaded_)
        drawText(target, "VIES", {lifeStart, top + 18.0F}, 12,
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
