#pragma once

#include "../core/GameConfig.h"

// Controls automatic world speed. The player stays at a stable screen X while
// the level scrolls from right to left at this speed.
class RunSpeedController
{
public:
    explicit RunSpeedController(const GameConfig& config = {});

    void update(float deltaSeconds);
    float getCurrentSpeed() const noexcept;
    void resetForLevel(const GameConfig& config) noexcept;

private:
    float acceleration_{12.0F};
    float maximumSpeed_{420.0F};
    float currentSpeed_{240.0F};
};
