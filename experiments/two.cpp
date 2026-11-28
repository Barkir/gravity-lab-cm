#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>

#include "engine/renderer.hpp"
#include "generic/physical/particle.hpp"
#include "engine/physics.hpp"
#include <chrono>
#include <memory>
#include <ratio>
#include <vector>

inline constexpr int WINDOW_WIDTH = 800;
inline constexpr int WINDOW_HEIGHT = 600;

using namespace PHYSICALGOVNO;
using namespace HUIENGINE;

namespace {

double avg(const std::vector<double>& vec) {
    double sum = 0.f;
    for (auto n : vec) {
        sum += n;
    }
    return sum / vec.size();
}

}

int main(void) {
    std::vector<PHYSICALGOVNO::CircleParticle> particles;
    auto ptr = std::make_unique<decltype(particles)>(particles);
    PhysicsEngine engine(std::move(ptr));

    CircleParticle one(Vector(400, 300), Vector(0, 0), 5);
    CircleParticle two(Vector(500, 300), Vector(0, 0), 5);

    const double G = 1.0; 
    const double distance = 100;

    const double m1 = one.getMass();
    const double m2 = two.getMass();
    const double totalMass = m1 + m2;

    const double omega = std::sqrt(
        G * totalMass / (distance * distance * distance)
    );

    one.setSpeed(Vector(
        0,
        -omega * distance * m2 / totalMass
    ));

    two.setSpeed(Vector(
        0,
        omega * distance * m1 / totalMass
    ));

    // engine.spawnParticles(200, 5, sf::Color::Blue);
    engine.spawnParticle(one);
    engine.spawnParticle(two);
    engine.setMheight(WINDOW_HEIGHT);
    engine.setMwidth(WINDOW_WIDTH);
    RendererEngine renderer(1000, 1000);    
    while (renderer.isOpen()) {
        engine.calculateParticlesDefault(2);
        renderer.draw(engine.getParticles());
        renderer.drawFPS();
        renderer.display();
        renderer.clear();
    }


}