#pragma once

#include "GameConfig.h"
#include "GameState.h"
#include "InputState.h"
#include "RunData.h"

#include "../audio/AudioManager.h"
#include "../ui/UIManager.h"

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

    // Integration hooks for the collision and level systems owned by Members 2 and 3.
    bool collectCoin(const std::string& coinId);
    void notifyPlayerDamaged();
    void notifyLevelCompleted();

private:
    void startNewRun();
    void continueToNextLevel();
    void returnToWelcome();

    GameConfig config_;
    RunData runData_;
    GameState state_{GameState::Welcome};
    UIManager uiManager_;
    AudioManager audioManager_;
};
