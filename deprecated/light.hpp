#pragma once

#include <raylib.h>
#include "vec.hpp"

#ifdef DBGDGB
#define ON_DEBUG(cmd) cmd
#else
#define ON_DEBUG(cmd) 
#endif
namespace Graphics {
struct Light {
    Vector direction;        
    Color clr = {0, 0, 0, 255};
    float intensity = 1.f;

public:
    Light(const Vector& direction, Color clr) : direction(direction.normalize()), clr(clr) {}
    Light(const Vector& direction, Color clr, float intensity) : direction(direction.normalize()), clr(clr), intensity(intensity) {}
public: // useful methods
    Light normalize() const {
        return Light(direction.normalize(), clr);
    }

public:
    Vector& getDirection() {
        return direction;
    }
    Color getColor() {
        return clr;
    }

    float getIntensity() {
        return intensity;
    }
};

}