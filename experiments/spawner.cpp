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

    std::vector<double> measurements;
    engine.spawnParticles(1000, 5.f, sf::Color::Yellow);
    engine.setMheight(WINDOW_HEIGHT);
    engine.setMwidth(WINDOW_WIDTH);
    RendererEngine renderer(1000, 1000);    
    while (renderer.isOpen()) {
        engine.calculateParticlesLeapfrog(0.5);
        renderer.draw(engine.getParticles());
        renderer.drawFPS();
        renderer.display();
        renderer.clear();
    }


}