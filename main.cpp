#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>

#include "engine/renderer.hpp"
#include "generic/physical/particle.hpp"
#include "engine/physics.hpp"
#include <memory>
#include <vector>

inline constexpr int WINDOW_WIDTH = 800;
inline constexpr int WINDOW_HEIGHT = 600;

using namespace PHYSICALGOVNO;
using namespace HUIENGINE;
int main(void) {
    std::vector<PHYSICALGOVNO::CircleParticle> particles;
    auto ptr = std::make_unique<decltype(particles)>(particles);
    PhysicsEngine engine(std::move(ptr));

    engine.spawnParticles(100, 5.f, sf::Color::Yellow);
    engine.setMheight(WINDOW_HEIGHT);
    engine.setMwidth(WINDOW_WIDTH);
    RendererEngine renderer(1000, 1000);    
    while (renderer.isOpen()) {

        engine.calculateParticlesDefault();
        renderer.draw(engine.getParticles());
        renderer.drawFPS();
        renderer.display();
        renderer.clear();
    }


}