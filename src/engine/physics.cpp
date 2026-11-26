#include "physics.hpp"
#include <algorithm>
#include <cmath>
#include <string>


static constexpr float COLLISION_OFFSET = 10.f;
using namespace HUIENGINE;
using namespace PHYSICALGOVNO;
void PhysicsEngine::calculateParticles() {

}


float PhysicsEngine::get_distance_between(const Particle& one, const Particle& two) const {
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
Vector PhysicsEngine::square_length_law_acceleration(const Particle& toAffect, const Particle& whichAffects) const {

    Vector deltaVec = toAffect.getPos() - whichAffects.getPos();
    auto r = deltaVec.getLength();
    deltaVec *= 1/(r*r);
    return deltaVec;
}

bool PhysicsEngine::is_collided(const CircleParticle& one, const CircleParticle& two) const {
    return get_distance_between(one, two) < (one.getRadius() + two.getRadius()) * 1.2f;
}

//! WARNING ! using constexpr variables to check if it is out of bounds
// SO NOW I USE GLOBAL VARIABLES YES SORRY IT IS BAD I KNOW BUT IM LAZZYYY :Ц
bool PhysicsEngine::out_of_bounds(const Particle& p) const {
    auto x = p.getPos().getX();
    auto y = p.getPos().getY();

    return x < 0 || y < 0 || x > 850.f || y > 650.f;
}