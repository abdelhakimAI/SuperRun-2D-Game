#include "core/RunData.h"

#include <cassert>

int main()
{
    RunData run;
    assert(run.lives == 3);
    assert(run.score == 0);
    assert(run.currentLevel == 1);

    assert(run.collectCoin("L1_COIN_01"));
    assert(run.score == 10);
    assert(run.hasCollectedCoin("L1_COIN_01"));
    assert(!run.collectCoin("L1_COIN_01"));
    assert(run.score == 10);
    assert(!run.collectCoin(""));

    run.addScore(-50);
    assert(run.score == 10);
    assert(run.loseLife());
    assert(run.lives == 2);
    assert(run.loadNextLevel());
    assert(run.currentLevel == 2);
    assert(run.loadNextLevel());
    assert(run.currentLevel == 3);
    assert(run.isFinalLevel());
    assert(!run.loadNextLevel());

    assert(run.loseLife());
    assert(run.loseLife());
    assert(run.isGameOver());
    assert(!run.loseLife());

    run.resetRun();
    assert(run.lives == 3);
    assert(run.score == 0);
    assert(run.currentLevel == 1);
    assert(run.collectedCoinIds.empty());
    return 0;
}
