#pragma once
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <vector>

namespace PHYSICALGOVNO {
class CircleParticle;
}

class RendererEngine {
    sf::RenderWindow window;

public:
    RendererEngine(int width, int height) : window(sf::VideoMode({width, height}), "gravity-lab") {}
public:
    bool inline isOpen() {
        return window.isOpen();
    }
    inline void clear() {
        window.clear();
    }

    inline void display() {
        window.display();
    }
public: // drawers
    void draw(const ::PHYSICALGOVNO::CircleParticle& particle);
    void draw(const std::vector<::PHYSICALGOVNO::CircleParticle>& particle);
};