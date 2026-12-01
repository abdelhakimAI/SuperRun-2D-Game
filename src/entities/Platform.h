#pragma once

#include "GameObject.h"

class Platform : public GameObject
{
public:
    Platform(std::string id, sf::FloatRect bounds, bool solid = true);

    bool isSolid() const noexcept;
    void draw(sf::RenderTarget& target, float scrollOffset) const override;
    void reset() override;

private:
    bool solid_{true};
};
