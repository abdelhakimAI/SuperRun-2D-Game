#pragma once

// Shared viewport and gameplay tuning values.
// Physics values are provisional because the GDD leaves exact tuning to team agreement.
struct GameConfig
{
    unsigned int windowWidth{1280};
    unsigned int windowHeight{720};
    unsigned int frameRateLimit{60};

    // Provisional values: confirm with Members 1 and 3 before gameplay tuning.
    float initialRunSpeed{240.0F};
    float runAcceleration{12.0F};
    float maximumRunSpeed{420.0F};
    float jumpVelocity{640.0F};
    float gravity{1600.0F};
    float slideDuration{0.70F};
    float protectionDuration{1.50F};
};
