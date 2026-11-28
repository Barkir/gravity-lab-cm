#pragma once
#include "vector/vec.hpp"
#include <SFML/Graphics/Color.hpp>

using namespace HUIGOVNO;

namespace PHYSICALGOVNO{
class Particle {
    Vector pos;
    Vector speed;
    double mass = 1.f;
    ::sf::Color color;

public: // constructor
    Particle(const Vector& pos, const Vector& speed, ::sf::Color color) : pos(pos), speed(speed), color(color) {}

public:

    double getMass() const {
        return mass;
    }
    const Vector& getSpeed() const {
        return speed;
    }
    const Vector& getPos() const {
        return pos;
    }

    const ::sf::Color& getColor() const {
        return color;
    }

    void setSpeed(const Vector& speed_) {
        speed = speed_;
    }

    void setPos(Vector&& pos_) {
        pos = pos_;
    }
};

class CircleParticle : public Particle {
    double radius;

public: // constructor 
    CircleParticle(const Vector& pos, const Vector& speed, double radius, ::sf::Color color=::sf::Color::Cyan) : Particle(pos, speed, color), radius(radius) {}
public: 
    double getRadius() const {
        return radius;
    }
}; 
}