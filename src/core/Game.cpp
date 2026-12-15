#include "Game.h"

#include "../world/Visuals.h"

#include <cmath>
#include <utility>
#include <vector>

Game::Game(GameConfig config)
    : config_(std::move(config)),
      player_({220.0F, 558.0F}),
      speedController_(config_)
{
    audioManager_.loadDefaultEffects();
}

void Game::handleInput(const InputState& input)
{
    frameInput_ = input;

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
    if (state_ != GameState::Playing ||
        !std::isfinite(deltaSeconds) || deltaSeconds <= 0.0F)
    {
        frameInput_ = {};
        return;
    }

    speedController_.update(deltaSeconds);
    levelManager_.update(deltaSeconds, speedController_.getCurrentSpeed());

    const bool wasSliding = player_.isSliding();
    if (player_.update(deltaSeconds, frameInput_, config_))
        audioManager_.play(SoundEffect::Jump);
    if (!wasSliding && player_.isSliding())
        audioManager_.play(SoundEffect::Slide);

    auto& level = levelManager_.getCurrentLevel();
    const std::vector<CollisionEvent> events = collisionManager_.checkPlayerCollisions(
        player_,
        level.getObjects(),
        level.getScrollOffset(),
        level.getLevelBottom()
    );

    bool playerDamaged = false;
    bool levelExitReached = false;

    for (const auto& event : events)
    {
        switch (event.type)
        {
            case CollisionEventType::CoinCollected:
                if (runData_.collectCoin(event.objectId))
                    audioManager_.play(SoundEffect::Coin);
                break;

            case CollisionEventType::EnemyStomped:
                audioManager_.play(SoundEffect::Stomp);
                break;

            case CollisionEventType::PlayerDamaged:
                playerDamaged = true;
                break;

            case CollisionEventType::ExitReached:
                levelExitReached = true;
                break;
        }
    }

    // Damage has priority over an exit if two objects overlap in the same frame.
    if (playerDamaged)
        notifyPlayerDamaged();
    else if (levelExitReached)
        notifyLevelCompleted();

    frameInput_ = {};
}

void Game::draw(sf::RenderTarget& target) const
{
    if (state_ == GameState::Playing || state_ == GameState::Paused)
    {
        levelManager_.draw(target);
        const sf::FloatRect bounds = player_.getBounds();
        WorldVisuals::drawRunner(target, player_.getPosition(), bounds.size.x,
                                 bounds.size.y, player_.isGrounded(),
                                 player_.isDescending(), player_.isSliding(),
                                 player_.isProtected());
    }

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
    {
        state_ = GameState::GameOver;
        return;
    }

    // Keep run-wide score/coin IDs, but reset this level's scroll and enemies.
    levelManager_.resetCurrentLevel(runData_.collectedCoinIds);
    player_.respawn(levelManager_.getCurrentLevel().getSpawnPoint(), config_);
    speedController_.resetForLevel(config_);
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
    levelManager_.loadLevel(runData_.currentLevel, runData_.collectedCoinIds);
    player_.resetForLevel(levelManager_.getCurrentLevel().getSpawnPoint(), config_);
    speedController_.resetForLevel(config_);
    state_ = GameState::Playing;
}

void Game::continueToNextLevel()
{
    if (!runData_.loadNextLevel())
    {
        state_ = GameState::Victory;
        return;
    }

    levelManager_.loadLevel(runData_.currentLevel, runData_.collectedCoinIds);
    player_.resetForLevel(levelManager_.getCurrentLevel().getSpawnPoint(), config_);
    speedController_.resetForLevel(config_);
    state_ = GameState::Playing;
}

void Game::returnToWelcome()
{
    runData_.resetRun();
    state_ = GameState::Welcome;
}

