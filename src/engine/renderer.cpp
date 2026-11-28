#include "engine/renderer.hpp"
#include "generic/physical/particle.hpp"
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#include <string>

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

double RendererEngine::draw(const std::vector<::PHYSICALGOVNO::CircleParticle>& particles) {
    for (auto particle : particles) {
        ON_DEBUG(std::cout << "DRAWING PARTICLE: " << particle.getPos().getX() << ", " << particle.getPos().getY() << "\n");
        draw(particle);
    }

    return 0;
}

void RendererEngine::drawFPS() {
    sf::Font font("/home/kirill/Projects/VychMaty/gravity/assets/Gohu/GohuFont11NerdFont-Regular.ttf"); 
    sf::Text fpsText(font);
    fpsText.setString("FPS: 0");
    fpsText.setCharacterSize(20);
    fpsText.setPosition({10.f, 10.f});
    fpsText.setFillColor(sf::Color::White);
    fpsText.setOutlineColor(sf::Color::Black);
    fpsText.setOutlineThickness(1.f);
    float elapsed = fpsClock.getElapsedTime().asSeconds();

    if (elapsed >= 0.5f) {
        fps = static_cast<float>(currentFrame) / elapsed;
        currentFrame = 0;
        fpsClock.restart();
    }
    fpsText.setString("FPS: " + std::to_string(static_cast<int>(fps)));
    window.draw(fpsText);
    ++currentFrame;
}