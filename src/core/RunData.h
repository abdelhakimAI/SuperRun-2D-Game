#pragma once

#include <limits>
#include <string>
#include <unordered_set>

// One source of truth for run-wide progress. A fresh run starts at Level 1.
struct RunData
{
    static constexpr int StartingLives = 3;
    static constexpr int CoinPoints = 10;
    static constexpr int LastLevel = 3;

    int lives{StartingLives};
    int score{0};
    int currentLevel{1};
    std::unordered_set<std::string> collectedCoinIds;

    void resetRun()
    {
        lives = StartingLives;
        score = 0;
        currentLevel = 1;
        collectedCoinIds.clear();
    }

    // Returns true only the first time a non-empty coin ID is recorded.
    bool rememberCoin(const std::string& coinId)
    {
        if (coinId.empty())
            return false;

        return collectedCoinIds.insert(coinId).second;
    }

    // A collected coin is worth exactly 10 points and can score only once.
    bool collectCoin(const std::string& coinId)
    {
        if (!rememberCoin(coinId))
            return false;

        addScore(CoinPoints);
        return true;
    }

    void addScore(int points)
    {
        if (points <= 0)
            return;

        const int remaining = std::numeric_limits<int>::max() - score;
        score += (points > remaining) ? remaining : points;
    }

    bool loseLife()
    {
        if (lives <= 0)
            return false;

        --lives;
        return true;
    }

    bool loadNextLevel()
    {
        if (currentLevel >= LastLevel)
            return false;

        ++currentLevel;
        return true;
    }

    bool hasCollectedCoin(const std::string& coinId) const
    {
        return collectedCoinIds.find(coinId) != collectedCoinIds.end();
    }

    bool isGameOver() const { return lives <= 0; }
    bool isFinalLevel() const { return currentLevel >= LastLevel; }
};
