#pragma once

// Application states shared by the game loop and UI.
enum class GameState
{
    Welcome,
    Playing,
    Paused,
    LevelComplete,
    GameOver,
    Victory
};
