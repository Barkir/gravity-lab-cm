#pragma once
#include "engine/particle.hpp"
#include <SFML/Graphics/RenderWindow.hpp>

class RendererEngine {
    const sf::RenderWindow& window;

public:
    RendererEngine(const sf::RenderWindow& window) : window(window) {}
public: // drawers
    void draw(CircleParticle particle);
};