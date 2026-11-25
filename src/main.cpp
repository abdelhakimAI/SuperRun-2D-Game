#include <SFML/Graphics.hpp>

#include <optional>

int main()
{
    // Temporary window shell: gameplay systems will be added by the team.
    sf::RenderWindow window(sf::VideoMode({1280u, 720u}), "SuperRun - Development Build");
    window.setFramerateLimit(60);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        window.clear(sf::Color(28, 38, 58));
        window.display();
    }

    return 0;
}
