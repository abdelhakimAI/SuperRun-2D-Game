#pragma once

#include "GameConfig.h"
#include "GameState.h"
#include "InputState.h"
#include "RunData.h"

#include "../audio/AudioManager.h"
#include "../player/Player.h"
#include "../player/RunSpeedController.h"
#include "../systems/CollisionManager.h"
#include "../ui/UIManager.h"
#include "../world/LevelManager.h"

#include <SFML/Graphics/RenderTarget.hpp>

#include <string>

class Game
{
public:
    explicit Game(GameConfig config = {});

    void handleInput(const InputState& input);
    void update(float deltaSeconds);
    void draw(sf::RenderTarget& target) const;

    const RunData& getRunData() const noexcept;
    GameState getState() const noexcept;
    bool shouldQuit() const noexcept;

    // Event hooks also make the boundaries clear for the other module owners.
    bool collectCoin(const std::string& coinId);
    void notifyPlayerDamaged();
    void notifyLevelCompleted();

private:
    void startNewRun(int startingLevel = 1);
    void continueToNextLevel();
    void returnToWelcome();

    GameConfig config_;
    RunData runData_;
    GameState state_{GameState::Welcome};
    InputState frameInput_{};

    Player player_;
    RunSpeedController speedController_;
    LevelManager levelManager_;
    CollisionManager collisionManager_;
    UIManager uiManager_;
    AudioManager audioManager_;
    int selectedLevel_{1};
    bool quitRequested_{false};
};

