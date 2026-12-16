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
#include <cstdlib>
#include <memory>
#include <ratio>
#include <vector>
#include <cstring>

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

enum class Compute {
    Leapfrog,
    Euler,
    R3
};

inline std::pair<Compute, int> getMethodAndNumber(int argc, char** argv) {
    char* end;
    int particles = 2;
    Compute method;
    for (int arg = 0; arg < argc; ++arg) {
        if (auto c = std::strtod(argv[arg], &end)) {
            particles = c;
        }
        if (!strcmp(argv[arg],"--leapfrog"))
            method = Compute::Leapfrog;
        if (!strcmp(argv[arg], "--symplectic"))
            method = Compute::Euler;
        if (!strcmp(argv[arg], "--R3"))
            method = Compute::R3;
        if (!strcmp(argv[arg], "--help")) {
            printf("<any number> - enter number of particles\n");
            printf("--leapfrog - run leapfrog pos calc");
            printf("--symplectic - run symplectic pos calc (default)\n");
            printf("example: `./spawner 100 --leapfrog`\n");
            return {Compute::Euler, -1};
        }
    }    
    return {method, particles};
}


int main(int argc, char** argv) {
    
    std::vector<PHYSICALGOVNO::CircleParticle> particles;
    auto ptr = std::make_unique<decltype(particles)>(particles);
    PhysicsEngine engine(std::move(ptr));
 
    std::pair<Compute, int> methodAndNumber = getMethodAndNumber(argc, argv);
    if (methodAndNumber.second < 0) return 0;
    std::vector<double> measurements;

    engine.spawnParticles(methodAndNumber.second, 5.f, sf::Color::Yellow);
    engine.setMheight(WINDOW_HEIGHT);
    engine.setMwidth(WINDOW_WIDTH);
    RendererEngine renderer(1000, 1000);

    while (renderer.isOpen()) {
        switch(methodAndNumber.first) {
            case Compute::Euler:
                engine.calculateParticlesDefault(0.1);
                break;
            case Compute::Leapfrog:
                engine.calculateParticlesLeapfrog(0.1);
                break;
            case Compute::R3:
                engine.calculateParticlesRK3(1);
        }
        renderer.draw(engine.getParticles());
        renderer.drawFPS();
        renderer.display();
        renderer.clear();
    }


}