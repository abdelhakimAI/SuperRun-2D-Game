#pragma once

#include "GameObject.h"

class Coin : public GameObject
{
public:
    static constexpr int Value = 10;

    Coin(std::string id, sf::FloatRect bounds);

    int getValue() const noexcept;
    bool collect() noexcept;
    void draw(sf::RenderTarget& target, float scrollOffset) const override;
    void reset() override;
};
