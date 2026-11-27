#include "engine/renderer.hpp"
#include "generic/physical/particle.hpp"
#include <SFML/Graphics/CircleShape.hpp>

using namespace PHYSICALGOVNO;
void RendererEngine::draw(const ::PHYSICALGOVNO::CircleParticle& particle) {
    sf::CircleShape circle(particle.getRadius());

    auto pos = particle.getPos();
    auto x = pos.getX();
    auto y = pos.getY();
    circle.setPosition({x, y});
    circle.setFillColor(particle.getColor());
    window.draw(circle);
}

void RendererEngine::draw(const std::vector<::PHYSICALGOVNO::CircleParticle>& particles) {
    for (auto particle : particles) {
        std::cout << "DRAWING PARTICLE: " << particle.getPos().getX() << ", " << particle.getPos().getY() << "\n";
        draw(particle);
    }
}