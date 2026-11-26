#include "particle.hpp"

#include "square.hpp"
#include "circle.hpp"
#include <algorithm>
#include <cmath>

using namespace Graphics;
using namespace Chemistry;


static unsigned char clampByte(float v) {
    v = std::clamp(v, 0.0f, 255.0f);
    return static_cast<unsigned char>(v + 0.5f); // round instead of truncate
}

void ChemistryParticle::draw(Color clr, ScreenObjects& screen) const {
    float speed = this->speed.getLength();

    // Pick a speed that should map to full brightness/color.
    // Tune this value depending on your simulation.
    constexpr float maxSpeed = 10.0f;

    // t goes from 0.0 to 1.0
    float t = std::clamp(speed / maxSpeed, 0.0f, 1.0f);

    Color newClr = {
        clampByte(clr.r * t),
        clampByte(clr.g * t),
        clampByte(clr.b * t),
        clr.a
    };

    switch (type) {
        case ParticleType::PARTICLE_CIRCLE: {
            Circle circle(pos, size);
            circle.draw(newClr, screen);
            break;
        }
        case ParticleType::PARTICLE_SQUARE: {
            Square square(Vector(pos.getX() - size, pos.getY() - size), 2 * size);
            square.draw(newClr, screen);
            break;
        }
    }
}