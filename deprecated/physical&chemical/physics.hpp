#pragma once

#include "particle.hpp"
#include "barrier.hpp"
#include "chemistry.hpp"

using namespace Chemistry;
using namespace Graphics;
namespace Graphics {
class ScreenObjects;
}
namespace Physics {
class PhysicsEngine {
    // TODO: bad, now vector is stored in the physics engine,
    // of course it needs to be stored outside, but for now I'll leave this one
    // next step is to write my own vector ???
    std::vector<ChemistryParticle> particles;
    std::vector<Barrier> barriers;
    Chemistry::ChemistryEngine chemistry;

    static constexpr size_t MAX_PARTICLES = 50;

public: // constructors
    PhysicsEngine(const std::vector<ChemistryParticle>& particles) : particles(particles) {}

public: // methods
    void calculateParticles();
    void drawAllParticles(Color clr, Graphics::ScreenObjects& screen) const;
    void drawAllBarriers(Color clr, Graphics::ScreenObjects& screen) const;

    void addBarrier(const Barrier& barrier) {
        barriers.push_back(barrier);
    }

    void addParticle(const ChemistryParticle& particle) {
        if (particles.size() < MAX_PARTICLES) {
            particles.push_back(particle);
        }
    }

    void updateAll();
private: // helper functions
    float get_distance_between(const ChemistryParticle& one, const ChemistryParticle& two) const;
    Vector square_length_law_acceleration(const ChemistryParticle& toAffect,
                                                const ChemistryParticle& whichAffects) const;
    bool is_collided(const ChemistryParticle& one, const ChemistryParticle& two) const;
    bool is_collided_with_barrier(const ChemistryParticle& particle, const Barrier& barrier) const;
    void bounce_from_barrier(ChemistryParticle& particle, const Barrier& barrier);
    bool out_of_bounds(const ChemistryParticle& p);
};

}