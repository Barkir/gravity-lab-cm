#pragma once
#include "vector/vec.hpp"
#include <SFML/Graphics/Color.hpp>

using namespace HUIGOVNO;

namespace PHYSICALGOVNO{
class Particle {
    Vector pos;
    Vector speed;
    ::sf::Color color;

public:
    const Vector& getSpeed() const {
        return speed;
    }
    const Vector& getPos() const {
        return pos;
    }

    void setSpeed(Vector&& speed_) {
        speed = speed_;
    }

    void setPos(Vector&& pos_) {
        pos = pos_;
    }
};

class CircleParticle : public Particle {
    double radius;

public:
    double getRadius() const {
        return radius;
    }
}; 
}