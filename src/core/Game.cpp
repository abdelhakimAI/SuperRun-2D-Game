#include "Game.h"

#include <cmath>

Game::Game(GameConfig config)
    : config_(config)
{
    // Sound files are optional. The manager loads only files that are present.
    audioManager_.loadDefaultEffects();
}

void Game::handleInput(const InputState& input)
{
    switch (state_)
    {
        case GameState::Welcome:
            if (input.confirmPressed || input.restartPressed)
                startNewRun();
            break;

        case GameState::Playing:
            if (input.restartPressed)
                startNewRun();
            else if (input.menuPressed)
                returnToWelcome();
            else if (input.pausePressed || input.cancelPressed)
                state_ = GameState::Paused;
            break;

        case GameState::Paused:
            if (input.menuPressed)
                returnToWelcome();
            else if (input.restartPressed)
                startNewRun();
            else if (input.confirmPressed || input.pausePressed || input.cancelPressed)
                state_ = GameState::Playing;
            break;

        case GameState::LevelComplete:
            if (input.confirmPressed)
                continueToNextLevel();
            else if (input.menuPressed)
                returnToWelcome();
            break;

        case GameState::GameOver:
            if (input.confirmPressed || input.restartPressed)
                startNewRun();
            else if (input.menuPressed)
                returnToWelcome();
            break;

        case GameState::Victory:
            if (input.restartPressed)
                startNewRun();
            else if (input.confirmPressed || input.menuPressed)
                returnToWelcome();
            break;
    }
}

void Game::update(float deltaSeconds)
{
    if (!std::isfinite(deltaSeconds) || deltaSeconds <= 0.0F)
        return;

    if (state_ != GameState::Playing)
        return;

    // Integration point: update Player, LevelManager and CollisionManager here
    // once Members 1-3 provide their agreed, implemented interfaces. This class
    // deliberately does not duplicate movement, scrolling or collision logic.
}

void Game::draw(sf::RenderTarget& target) const
{
    uiManager_.draw(target, runData_, state_);
}

const RunData& Game::getRunData() const noexcept
{
    return runData_;
}

GameState Game::getState() const noexcept
{
    return state_;
}

bool Game::collectCoin(const std::string& coinId)
{
    if (state_ != GameState::Playing || !runData_.collectCoin(coinId))
        return false;

    audioManager_.play(SoundEffect::Coin);
    return true;
}

void Game::notifyPlayerDamaged()
{
    if (state_ != GameState::Playing || !runData_.loseLife())
        return;

    audioManager_.play(SoundEffect::Hurt);

    if (runData_.isGameOver())
        state_ = GameState::GameOver;

    // When a life remains, the Player/Level owners perform current-level
    // respawn, enemy/scroll reset and the documented protection period.
}

void Game::notifyLevelCompleted()
{
    if (state_ != GameState::Playing)
        return;

    audioManager_.play(SoundEffect::LevelComplete);
    state_ = runData_.isFinalLevel() ? GameState::Victory : GameState::LevelComplete;
}

void Game::startNewRun()
{
    runData_.resetRun();
    state_ = GameState::Playing;
}

void Game::continueToNextLevel()
{
    state_ = runData_.loadNextLevel() ? GameState::Playing : GameState::Victory;
}

void Game::returnToWelcome()
{
    runData_.resetRun();
    state_ = GameState::Welcome;
}
