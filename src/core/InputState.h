#pragma once

#include <SFML/System/Vector2.hpp>

// Edge-triggered input collected once per window frame by main.cpp.
// Player movement consumes jumpPressed/slidePressed; Game consumes state actions.
struct InputState
{
    bool jumpPressed{false};
    bool slidePressed{false};
    bool pausePressed{false};
    bool confirmPressed{false};
    bool cancelPressed{false};
    bool restartPressed{false};
    bool menuPressed{false};
    bool leftPressed{false};
    bool rightPressed{false};
    bool mousePressed{false};
    sf::Vector2i mousePosition{};
};

