#pragma once

namespace HUIENGINE {
class PhysicsEngine {
    const std::vector<Particle>& particles;

public: // constructors
    PhysicsEngine(const std::vector<ChemistryParticle>& particles) : particles(particles) {}

public: // methods

    template<enum Method method>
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