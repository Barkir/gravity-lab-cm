#include "physics.hpp"
#include "vec.hpp"
#include "screenObj.hpp"
#include <algorithm>
#include <cmath>
#include <string>
#include <raylib.h>

using namespace Physics;
using namespace Chemistry;
using namespace Graphics;

static constexpr float COLLISION_OFFSET = 10.f;

void PhysicsEngine::calculateParticles() {

    // at first remove all the elements which are out of bounds
    particles.erase(std::remove_if(particles.begin(), particles.end(), 
                        [&](const auto& p) { return out_of_bounds(p);}),
                        particles.end());

    for (auto& changingParticle : particles) {
        Vector speedToChange = changingParticle.getSpeed();
        for (auto& particle : particles) {
            if (!changingParticle.isReady()) { changingParticle.updateTimeout(); continue; }
            if (&changingParticle == &particle) continue; // particle must not affect itself
            if (!is_collided(changingParticle, particle)) { // also check for particle timeout
                speedToChange += square_length_law_acceleration(changingParticle, particle);
            } else { // if it is collided then just send the particle backwards
                // TODO: make cooler simulaiton for collision ! ! !
                speedToChange *= (-1.f);
            }
        }
        changingParticle.setSpeed(speedToChange);
        changingParticle.setPos(changingParticle.getPos() + speedToChange);
        for (auto& barrier : barriers) {
            if (is_collided_with_barrier(changingParticle, barrier)) {
                bounce_from_barrier(changingParticle, barrier);
            }
        }
    }
}


void PhysicsEngine::drawAllParticles(Color clr, ScreenObjects& screen) const {
    std::string curSz = std::string("ptcls: ") + std::to_string(particles.size());
    DrawText(curSz.c_str(), 5, 5, 20, {255, 255, 255, 255});
    for (auto particle : particles) {
        particle.draw(clr, screen);
    }
}
// ======================================================
// HELPER FUNCTIONS !!! ONLY FOR INTERNAL USAGE !   | | |
// ======================================================
float PhysicsEngine::get_distance_between(const ChemistryParticle& one, const ChemistryParticle& two) const {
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
Vector PhysicsEngine::square_length_law_acceleration(const ChemistryParticle& toAffect, const ChemistryParticle& whichAffects) const {

    Vector deltaVec = toAffect.getPos() - whichAffects.getPos();
    auto r = deltaVec.getLength();
    deltaVec *= 1/(r*r);
    return deltaVec;
}

bool PhysicsEngine::is_collided(const ChemistryParticle& one, const ChemistryParticle& two) const {
    return get_distance_between(one, two) < (one.getSize() + two.getSize()) * 1.2f;
}

void PhysicsEngine::drawAllBarriers(Color clr, ScreenObjects& screen) const {
    for (auto& barrier : barriers) {
        barrier.draw(clr, screen);
    }
}

bool PhysicsEngine::is_collided_with_barrier(const ChemistryParticle& particle, const Barrier& barrier) const {
    auto particleX = particle.getPos().getX();
    auto particleY = particle.getPos().getY();

    auto xBarrier = barrier.getPos().getX();
    auto yBarrier = barrier.getPos().getY();

    auto rightBarrierX = xBarrier + barrier.getWidth();
    auto lowBarrierY = yBarrier + barrier.getHeight();


    ON_DEBUG(printf("x: %.1f \t\t| y: %.1f \t\t||| xB: %.1f, xBr: %.1f -- yB: %.1f, yBl: %.1f", particleX, particleY,
                                                                    xBarrier, rightBarrierX,
                                                                    yBarrier, lowBarrierY));


    if (particleX < rightBarrierX && particleX > xBarrier) {
        if (particleY > yBarrier - COLLISION_OFFSET && particleY < lowBarrierY) {
            ON_DEBUG(printf("\t ✅\n"));         
            return true;
        }
        if (particleY < lowBarrierY - COLLISION_OFFSET && particleY > yBarrier) {
            ON_DEBUG(printf("\t ✅\n"));         
            return true;
        }    
    }

    if (particleY < lowBarrierY && particleY > yBarrier) {
        if (particleX < rightBarrierX + COLLISION_OFFSET && particleX > xBarrier) {
            ON_DEBUG(printf("\t ✅\n"));    
            return true;
        }
        if (particleX > xBarrier - COLLISION_OFFSET && particleX < rightBarrierX) {   
            ON_DEBUG(printf("\t ✅\n"));    
            return true;
        }         
    }

    ON_DEBUG(printf("\t ❌\n"));
    return false;
}

void PhysicsEngine::bounce_from_barrier(ChemistryParticle& particle, const Barrier& barrier) {
    Vector newSpeed = particle.getSpeed();

    // TODO: some shitty code based on barriers longer side !
    // I think this can be considered cringe ....
    auto height = barrier.getHeight();
    auto width = barrier.getWidth();

    Vector projection(0, 0);
    if (height > width) {
        projection = barrier.getHorizontalVec();
    } else {
        projection = barrier.getVerticalVec();
    }


    newSpeed.setPhi(2 * projection.getPhi() - newSpeed.getPhi());
    newSpeed *= barrier.getElasticity();
    particle.setSpeed(newSpeed);
    

}


//! WARNING ! using constexpr variables to check if it is out of bounds
// SO NOW I USE GLOBAL VARIABLES YES SORRY IT IS BAD I KNOW BUT IM LAZZYYY :Ц
bool PhysicsEngine::out_of_bounds(const ChemistryParticle& p) {
    auto x = p.getPos().getX();
    auto y = p.getPos().getY();

    return x < 0 || y < 0 || x > 850.f || y > 650.f;
}