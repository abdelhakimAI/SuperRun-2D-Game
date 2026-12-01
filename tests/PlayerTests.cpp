#include "player/Player.h"
#include "player/RunSpeedController.h"

#include <cassert>
#include <cmath>

int main()
{
    GameConfig config;
    config.initialRunSpeed = 200.0F;
    config.runAcceleration = 20.0F;
    config.maximumRunSpeed = 240.0F;
    config.jumpVelocity = 600.0F;
    config.gravity = 1500.0F;
    config.slideDuration = 0.5F;
    config.protectionDuration = 1.0F;

    RunSpeedController speed(config);
    assert(std::abs(speed.getCurrentSpeed() - 200.0F) < 0.01F);
    speed.update(1.0F);
    assert(std::abs(speed.getCurrentSpeed() - 220.0F) < 0.01F);
    speed.update(5.0F);
    assert(std::abs(speed.getCurrentSpeed() - 240.0F) < 0.01F);
    speed.resetForLevel(config);
    assert(std::abs(speed.getCurrentSpeed() - 200.0F) < 0.01F);

    Player player({220.0F, 558.0F});
    assert(player.isGrounded());
    const auto startBounds = player.getBounds();

    InputState jump;
    jump.jumpPressed = true;
    assert(player.update(0.016F, jump, config));
    assert(!player.isGrounded());
    assert(!player.isDescending());
    assert(player.getPosition().y < 558.0F);

    // A second jump press while airborne must not create a double jump.
    assert(!player.update(0.016F, jump, config));
    assert(player.getBounds().position.x == startBounds.position.x);

    player.landOn(620.0F);
    assert(player.isGrounded());
    assert(std::abs(player.getBounds().position.y + player.getBounds().size.y - 620.0F) < 0.01F);

    InputState slide;
    slide.slidePressed = true;
    player.update(0.016F, slide, config);
    assert(player.isSliding());
    assert(std::abs(player.getBounds().size.y - Player::SlideHeight) < 0.01F);
    player.update(0.6F, InputState{}, config);
    assert(!player.isSliding());
    assert(std::abs(player.getBounds().size.y - Player::Height) < 0.01F);
    assert(std::abs(player.getBounds().position.y + Player::Height - 620.0F) < 0.01F);

    player.stompBounce();
    assert(!player.isGrounded());
    assert(!player.isDescending());

    // Respawn must restore the exact spawn position even after a slide or bounce.
    player.respawn({220.0F, 558.0F}, config);
    assert(player.isGrounded());
    assert(player.isProtected());
    assert(std::abs(player.getPosition().y - 558.0F) < 0.01F);
    player.update(1.1F, InputState{}, config);
    assert(!player.isProtected());

    player.respawn({220.0F, 558.0F}, config);
    player.releaseGround();
    assert(!player.isGrounded());
    return 0;
}
