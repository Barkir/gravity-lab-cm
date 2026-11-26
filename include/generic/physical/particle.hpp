#pragma once
#include "vector/vec.hpp"
#include <SFML/Graphics/Color.hpp>

using namespace HUIGOVNO;

namespace PHYSICALGOVNO{
class CirlceParticle {
    double radius;
    Vector pos;
    ::sf::Color color;

public:
    const Vector& getPos() {
        return pos;
    }

    double getRadius() {
        return radius;
    }
}; 
}