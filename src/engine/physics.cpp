#include "physics.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <string>
#include <iostream>
#include <random>


static constexpr float COLLISION_OFFSET = 10.f;
using namespace HUIENGINE;
using namespace PHYSICALGOVNO;

#ifndef DBGDBG
#define ON_DEBUG(code) code
#else
#define ON_DEBUG(code)
#endif

namespace { // helper methods 
float get_distance_between(const Particle& one, const Particle& two) {
    // WARNING ! 
    // also in this function I consider that the origin of pos is always on (0, 0)
    // if you ever try to change something, this thing might not work correct i think if 
    // pos vectors have different origins

    Vector delta = one.getPos() - two.getPos();
    return delta.getLength();
}

// helper function to count acceleration
// returns m / r^2
// BE CAREFUL ! 
// the first particle is the one toAffect
// and the second one is the one which affected
Vector square_length_law_acceleration(const Particle& toAffect, const Particle& whichAffects) {

    Vector deltaVec = whichAffects.getPos() - toAffect.getPos();
    auto r = deltaVec.getLength();
    if (r < 10e-1) return Vector(0, 0);
    deltaVec *= 1.0 * whichAffects.getMass() /(r*r*r);
    return deltaVec;
}

bool is_collided(const CircleParticle& one, const CircleParticle& two) {
    return get_distance_between(one, two) < (one.getRadius() + two.getRadius()) * 1.2f;
}

//! WARNING ! using constexpr variables to check if it is out of bounds
// SO NOW I USE GLOBAL VARIABLES YES SORRY IT IS BAD I KNOW BUT IM LAZZYYY :Ц
bool out_of_bounds(const Particle& p) {
    auto x = p.getPos().getX();
    auto y = p.getPos().getY();

    return x < 0 || y < 0 || x > 850.f || y > 650.f;
}
}
static std::mt19937& rng() {
    static std::mt19937 gen{std::random_device{}()};
    return gen;
} 
// x, y = f(N); x and y are in [0, 1]
inline std::pair<double, double> randomPos(double width, double height, double radius) {
    std::uniform_real_distribution<double> dx(radius, width - radius);
    std::uniform_real_distribution<double> dy(radius, height - radius);

    return std::pair<double, double>(dx(rng()), dy(rng()));
}

void PhysicsEngine::spawnParticle(const CircleParticle& particle) {
    particles->push_back(particle);
}
void PhysicsEngine::spawnParticles(int N, double radius, ::sf::Color clr) {
    particles->reserve(N);

    for (int i = 0; i < N; ++i) {
        auto pr = randomPos(mwidth, mheight, radius);
        CircleParticle particle(/*pos=*/ Vector(pr.first, pr.second), 
                                /*speed=*/ Vector(pr.first / 100, pr.second / 100),  
                                /*radius=*/ radius, clr);
        ON_DEBUG(std::cout << "PARTICLE#" << i << ": " << pr.first << "," << pr.second << "\n");    
        particles->push_back(particle);
    }
    ON_DEBUG(std::cout << "SPAWNED " << N << " PARTICLES\n");
}

double PhysicsEngine::calculateParticlesRK3(double dt) {
    size_t particles_sz = particles->size();
    ON_DEBUG(std::cout << "SIZE = " << particles_sz << "\n");

    auto computeAccelerations = [&]() {
        std::vector<Vector> accelerations(particles_sz, Vector(0, 0));

        for (size_t particleToChange = 0; particleToChange < particles_sz; ++particleToChange) {
            Vector accelerationSum(0, 0);
            auto c = (*particles)[particleToChange];
            for (size_t particle = 0; particle < particles_sz; ++particle) {
                if (particleToChange == particle) continue;
                auto p = (*particles)[particle];
                accelerationSum += square_length_law_acceleration(c, p);
            }
            accelerations[particleToChange] = accelerationSum;
        }
        return accelerations;
    };

    // u_n
    std::vector<Vector> orig_pos(particles_sz);
    std::vector<Vector> orig_speed(particles_sz);

    // k1
    std::vector<Vector> k1_pos(particles_sz);
    std::vector<Vector> k1_speed(particles_sz);
    // k2
    std::vector<Vector> k2_pos(particles_sz); 
    std::vector<Vector> k2_speed(particles_sz);
    // k3
    std::vector<Vector> k3_pos(particles_sz); 
    std::vector<Vector> k3_speed(particles_sz);


    // copy particles to orig pos
    for (size_t particle = 0; particle < particles_sz; ++particle) {
        auto p = (*particles)[particle];
        orig_pos[particle] = p.getPos();
        orig_speed[particle] = p.getSpeed();
    }

    // compute accelerations (f(t, u))
    auto accelerations = computeAccelerations();

    // stage 1
    for (size_t i = 0; i < particles_sz; ++i) {
        auto speed_k1 = accelerations[i] * dt;
        auto pos_k1 = orig_speed[i] * dt;
    
        k1_speed[i] = speed_k1;
        k1_pos[i] = pos_k1;
    }

    // stage 2
    for (size_t i = 0; i < particles_sz; ++i) {
        (*particles)[i].setPos(orig_pos[i] + k1_pos[i] * 0.5);
    }    

    auto acc_k2 = computeAccelerations();
    for (size_t i = 0; i < particles_sz; ++i) {
        Vector trial = orig_speed[i] + k1_speed[i] * 0.5;
        k2_speed[i] = acc_k2[i] * dt;
        k2_pos[i] = trial * dt;
    }
    // stage 3

    for (size_t i = 0; i < particles_sz; ++i) {
        (*particles)[i].setPos(orig_pos[i] - k1_pos[i] + k2_pos[i] * 2);
    }    

    auto acc_k3 = computeAccelerations();
    for (size_t i = 0; i < particles_sz; ++i) {
        Vector trial = orig_speed[i] - k1_speed[i] + k2_speed[i] * 2;
        k3_speed[i] = acc_k3[i] * dt;
        k3_pos[i] = trial * dt;
    }

    for (size_t i = 0; i < particles_sz; ++i) {
        Vector new_pos = orig_pos[i] + (k1_pos[i] + k2_pos[i] * 4.0 + k3_pos[i]) * (1.0 / 6.0);
        Vector new_vel = orig_speed[i] + (k1_speed[i] + k2_speed[i] * 4.0 + k3_speed[i]) * (1.0 / 6.0);

        (*particles)[i].setPos(std::move(new_pos));
        (*particles)[i].setSpeed(new_vel);
    }
    return 0;
}

double PhysicsEngine::calculateParticlesLeapfrog(double dt) {
    size_t particles_sz = particles->size();
    ON_DEBUG(std::cout << "SIZE = " << particles_sz << "\n");

    auto computeAccelerations = [&]() {
        std::vector<Vector> accelerations(particles_sz, Vector(0, 0));

        for (size_t particleToChange = 0; particleToChange < particles_sz; ++particleToChange) {
            Vector accelerationSum(0, 0);
            auto c = (*particles)[particleToChange];
            for (size_t particle = 0; particle < particles_sz; ++particle) {
                if (particleToChange == particle) continue;
                auto p = (*particles)[particle];
                accelerationSum += square_length_law_acceleration(c, p);
            }
            accelerations[particleToChange] = accelerationSum;
        }
        return accelerations;
    };

    std::vector<Vector> accelerations = computeAccelerations();

    for (size_t p = 0; p < particles_sz; ++p) {
        CircleParticle& particle = (*particles)[p];
        particle.setSpeed(particle.getSpeed() + accelerations[p] * (0.5 * dt));
    }

    for (size_t p = 0; p < particles_sz; ++p) {
        CircleParticle& particle = (*particles)[p];
        particle.setPos(particle.getPos() + particle.getSpeed() * dt);
    }

    accelerations = computeAccelerations();

    for (size_t p = 0; p < particles_sz; ++p) {
        CircleParticle& particle = (*particles)[p];
        particle.setSpeed(particle.getSpeed() + accelerations[p] * (0.5 * dt));
    }

    return 0;
}
double PhysicsEngine::calculateParticlesDefault(double dt) {
    size_t particles_sz = particles->size();
    ON_DEBUG(std::cout << "SIZE = " << particles_sz << "\n");

    std::vector<Vector> accelerations(particles_sz, Vector(0, 0));

    for (size_t particleToChange = 0; particleToChange < particles_sz; ++particleToChange) {
        Vector accelerationSum(0, 0);
        auto c = (*particles)[particleToChange];
        for (size_t particle = 0; particle < particles_sz; ++particle) {
            if (particleToChange == particle) continue;
            auto p = (*particles)[particle];
            accelerationSum += square_length_law_acceleration(c, p);
        }
        accelerations[particleToChange] = accelerationSum;
    }
    for (size_t p = 0; p < particles_sz; ++p) {
        CircleParticle& particle = (*particles)[p];
        auto newSpeed = particle.getSpeed() + accelerations[p] * dt;
        particle.setSpeed(newSpeed);
        particle.setPos(particle.getPos() + newSpeed * dt);    
    }

    return 0;
}

double PhysicsEngine::calculateParticlesBarnesHut() {

}
