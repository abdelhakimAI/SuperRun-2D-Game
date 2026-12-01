#include "RunSpeedController.h"

#include <algorithm>
#include <cmath>

RunSpeedController::RunSpeedController(const GameConfig& config)
{
    resetForLevel(config);
}

void RunSpeedController::update(float deltaSeconds)
{
    if (!std::isfinite(deltaSeconds) || deltaSeconds <= 0.0F)
        return;

    currentSpeed_ = std::min(maximumSpeed_, currentSpeed_ + acceleration_ * deltaSeconds);
}

float RunSpeedController::getCurrentSpeed() const noexcept
{
    return currentSpeed_;
}

void RunSpeedController::resetForLevel(const GameConfig& config) noexcept
{
    currentSpeed_ = std::max(0.0F, config.initialRunSpeed);
    acceleration_ = std::max(0.0F, config.runAcceleration);
    maximumSpeed_ = std::max(currentSpeed_, config.maximumRunSpeed);
}
