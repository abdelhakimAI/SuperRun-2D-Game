#include "core/Game.h"

#include <SFML/Graphics.hpp>

#include <optional>

namespace
{
void mapKeyPress(sf::Keyboard::Scancode key, InputState& input)
{
    switch (key)
    {
        case sf::Keyboard::Scancode::Space:
        case sf::Keyboard::Scancode::Up:
            input.jumpPressed = true;
            break;

        case sf::Keyboard::Scancode::Down:
        case sf::Keyboard::Scancode::S:
            input.slidePressed = true;
            break;

        case sf::Keyboard::Scancode::Escape:
            input.cancelPressed = true;
            break;

        case sf::Keyboard::Scancode::P:
            input.pausePressed = true;
            break;

        case sf::Keyboard::Scancode::Enter:
            input.confirmPressed = true;
            break;

        case sf::Keyboard::Scancode::R:
            input.restartPressed = true;
            break;

        case sf::Keyboard::Scancode::M:
            input.menuPressed = true;
            break;

        case sf::Keyboard::Scancode::Left:
            input.leftPressed = true;
            break;

        case sf::Keyboard::Scancode::Right:
            input.rightPressed = true;
            break;

        default:
            break;
    }
}
} // namespace

int main()
{
    const GameConfig config{};
    sf::RenderWindow window(
        sf::VideoMode({config.windowWidth, config.windowHeight}),
        "SuperRun"
    );
    window.setFramerateLimit(config.frameRateLimit);
    window.setKeyRepeatEnabled(false);

    Game game(config);
    sf::Clock frameClock;

    while (window.isOpen())
    {
        InputState input{};

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                mapKeyPress(keyPressed->scancode, input);
            }
            else if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mousePressed->button == sf::Mouse::Button::Left)
                {
                    input.mousePressed = true;
                    input.mousePosition = mousePressed->position;
                }
            }
        }

        if (!window.isOpen())
            break;

        if (!input.mousePressed)
            input.mousePosition = sf::Mouse::getPosition(window);

        game.handleInput(input);
        if (game.shouldQuit())
        {
            window.close();
            break;
        }
        const float deltaSeconds = frameClock.restart().asSeconds();
        game.update(deltaSeconds);

        window.clear(sf::Color(18, 28, 48));
        game.draw(window);
        window.display();
    }

    return 0;
}

