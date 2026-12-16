#pragma once

#include "physical/particle.hpp"
#include <vector>
#include <memory>
#include <functional>

using namespace PHYSICALGOVNO;
namespace HUIENGINE {
class PhysicsEngine {
    std::unique_ptr<std::vector<CircleParticle>> particles;

private: // some fields
    int mwidth = 800;
    int mheight = 600;
public: // constructors
    explicit PhysicsEngine(std::unique_ptr<std::vector<CircleParticle>> particles) : particles(std::move(particles)) {}

public: // methods

    double calculateParticlesRK3(double dt);
    double calculateParticlesLeapfrog(double dt);
    double calculateParticlesDefault(double dt);
    double calculateParticlesBarnesHut();  
    double calculateParticlesImplicitMidPoint(double dt);
    void spawnParticles(int N, double radius, ::sf::Color clr);
    void spawnParticle(const CircleParticle& particle);
public: // getters && setters
    void setMwidth(int val) {
        mwidth = val;
    } 
    void setMheight(int val) {
        mheight = val;
    } 

    const std::vector<CircleParticle>& getParticles() {
        return *particles;
    }
};
}