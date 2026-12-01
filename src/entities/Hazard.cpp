#include "Hazard.h"

#include <utility>

Hazard::Hazard(std::string id, sf::FloatRect bounds)
    : GameObject(std::move(id), ObjectType::Hazard, bounds)
{
}

void Hazard::draw(sf::RenderTarget& target, float scrollOffset) const
{
    if (!active_)
        return;

    const sf::FloatRect screen = getScreenBounds(scrollOffset);
    sf::ConvexShape spikes;
    spikes.setPointCount(3);
    spikes.setPoint(0, {0.0F, screen.size.y});
    spikes.setPoint(1, {screen.size.x / 2.0F, 0.0F});
    spikes.setPoint(2, {screen.size.x, screen.size.y});
    spikes.setPosition(screen.position);
    spikes.setFillColor(sf::Color(225, 75, 82));
    spikes.setOutlineThickness(2.0F);
    spikes.setOutlineColor(sf::Color(90, 35, 45));
    target.draw(spikes);
}
