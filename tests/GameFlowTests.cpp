#include "core/Game.h"

#include <cassert>

int main()
{
    Game game;
    assert(game.getState() == GameState::Welcome);
    assert(game.getRunData().lives == 3);

    InputState confirm;
    confirm.confirmPressed = true;
    game.handleInput(confirm);
    assert(game.getState() == GameState::LevelSelect);
    game.handleInput(confirm);
    assert(game.getState() == GameState::Playing);
    assert(game.getRunData().currentLevel == 1);
    assert(game.getRunData().lives == 3);

    assert(game.collectCoin("L1_COIN_01"));
    assert(!game.collectCoin("L1_COIN_01"));
    assert(game.getRunData().score == 10);

    // A non-final exit presents Level Complete; confirmation loads Level 2.
    game.notifyLevelCompleted();
    assert(game.getState() == GameState::LevelComplete);
    game.handleInput(confirm);
    assert(game.getState() == GameState::Playing);
    assert(game.getRunData().currentLevel == 2);
    assert(game.getRunData().score == 10);

    game.notifyLevelCompleted();
    game.handleInput(confirm);
    assert(game.getState() == GameState::Playing);
    assert(game.getRunData().currentLevel == 3);

    // Final level exit produces Victory instead of a fourth level.
    game.notifyLevelCompleted();
    assert(game.getState() == GameState::Victory);
    assert(game.getRunData().score == 10);

    // A fresh run resets lives, score, level and coin IDs.
    InputState restart;
    restart.restartPressed = true;
    game.handleInput(restart);
    assert(game.getState() == GameState::Playing);
    assert(game.getRunData().lives == 3);
    assert(game.getRunData().score == 0);
    assert(game.getRunData().currentLevel == 1);
    assert(game.getRunData().collectedCoinIds.empty());

    game.notifyPlayerDamaged();
    assert(game.getRunData().lives == 2);
    assert(game.getState() == GameState::Playing);
    assert(game.getRunData().currentLevel == 1);

    game.notifyPlayerDamaged();
    game.notifyPlayerDamaged();
    assert(game.getRunData().lives == 0);
    assert(game.getState() == GameState::GameOver);

    InputState gameOverMenuClick;
    gameOverMenuClick.mousePressed = true;
    gameOverMenuClick.mousePosition = {940, 478};
    game.handleInput(gameOverMenuClick);
    assert(game.getState() == GameState::Welcome);

    Game retryGame;
    retryGame.handleInput(confirm);
    retryGame.handleInput(confirm);
    retryGame.notifyPlayerDamaged();
    retryGame.notifyPlayerDamaged();
    retryGame.notifyPlayerDamaged();
    assert(retryGame.getState() == GameState::GameOver);
    InputState gameOverRetryClick;
    gameOverRetryClick.mousePressed = true;
    gameOverRetryClick.mousePosition = {550, 478};
    retryGame.handleInput(gameOverRetryClick);
    assert(retryGame.getState() == GameState::Playing);
    assert(retryGame.getRunData().lives == 3);

    // The title opens level selection; a mouse click can launch any level directly.
    Game levelSelectGame;
    levelSelectGame.handleInput(confirm);
    assert(levelSelectGame.getState() == GameState::LevelSelect);
    InputState chooseThirdLevel;
    chooseThirdLevel.mousePressed = true;
    chooseThirdLevel.mousePosition = {1000, 350};
    levelSelectGame.handleInput(chooseThirdLevel);
    assert(levelSelectGame.getState() == GameState::Playing);
    assert(levelSelectGame.getRunData().currentLevel == 3);

    // Result screens keep the same buttons for exits, victory and failure.
    Game resultFlowGame;
    resultFlowGame.handleInput(confirm);
    resultFlowGame.handleInput(confirm);
    resultFlowGame.notifyLevelCompleted();
    InputState nextLevelClick;
    nextLevelClick.mousePressed = true;
    nextLevelClick.mousePosition = {550, 478};
    resultFlowGame.handleInput(nextLevelClick);
    assert(resultFlowGame.getState() == GameState::Playing);
    assert(resultFlowGame.getRunData().currentLevel == 2);

    resultFlowGame.notifyLevelCompleted();
    resultFlowGame.handleInput(confirm);
    assert(resultFlowGame.getState() == GameState::Playing);
    assert(resultFlowGame.getRunData().currentLevel == 3);
    resultFlowGame.notifyLevelCompleted();
    assert(resultFlowGame.getState() == GameState::Victory);
    InputState victoryMenuClick;
    victoryMenuClick.mousePressed = true;
    victoryMenuClick.mousePosition = {940, 478};
    resultFlowGame.handleInput(victoryMenuClick);
    assert(resultFlowGame.getState() == GameState::Welcome);
    return 0;
}
