#pragma once

#include "physical/particle.hpp"
#include <vector>

using namespace PHYSICALGOVNO;
namespace HUIENGINE {
class PhysicsEngine {
    const std::vector<Particle>& particles;

public: // constructors
    PhysicsEngine(const std::vector<Particle>& particles) : particles(particles) {}

public: // methods
    void calculateParticles();

private: // helper functions
    float get_distance_between(const Particle& one, const Particle& two) const;
    Vector square_length_law_acceleration(const Particle& toAffect,
                                                const Particle& whichAffects) const;
    bool is_collided(const CircleParticle& one, const CircleParticle& two) const;
    bool out_of_bounds(const Particle& p) const ;
};

}