#pragma once

#include "object.hpp"
#include "screenObj.hpp"
#include "vec.hpp"

enum class ParticleType {
    PARTICLE_SQUARE,
    PARTICLE_CIRCLE

};

using namespace Graphics;

namespace Chemistry {
class ChemistryParticle : public Object {
private:
    ParticleType type;
    Vector pos;
    Vector speed;
    float size = 5.f;
    int timeout = 1000; // frames
public: // constructors
    
    ChemistryParticle(ParticleType type, float size) : type(type), pos(0, 0), speed(0, 0),
                                                        size(size) {}
    ChemistryParticle(ParticleType type, Vector pos, float size) : type(type), pos(pos), speed(0, 0),
                                                                    size(size) {}

    ChemistryParticle(ParticleType type) : type(type), pos(0, 0), speed(0, 0) {}
    ChemistryParticle(ParticleType type, Vector pos) : type(type), pos(pos), speed(0, 0) {}

public: // getters & setters
    ParticleType getParticleType() const {
        return type;
    };

    const Vector& getPos() const {
        return pos;
    }

    int getTimeout() const {
        return timeout;
    }

    bool isReady() {
        return timeout == 0;
    }
    void updateTimeout() {
        if (timeout > 0) {
            timeout--;
        } 
    }
    float getSize() const {
        return size;
    }

    void setPos(const Vector& newPos) {
        pos = newPos;
    }

    void move(Vector& vec) {
        pos = vec;
    }

    const Vector& getSpeed() const {
        return speed;
    }
    void setSpeed(const Vector& newSpeed) {
        speed = newSpeed;
    }

public: // methods
    void draw(Color clr, ScreenObjects& screen) const override;
    void onEvent(const Event& e) override {};
};

}
