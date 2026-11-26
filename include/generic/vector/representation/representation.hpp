#pragma once

#include <cmath>
#include <memory>
#include <stdio.h>

#define DBGDBG

#ifdef DBGDGB
#define ON_DEBUG(cmd) cmd
#else
#define ON_DEBUG(cmd) 
#endif

namespace HUIGOVNO {

enum class RepresentationType {
    XYZ,
    Phi
};

class AbstractRepresentation {
public:
    virtual RepresentationType type() const = 0;
    virtual std::unique_ptr<AbstractRepresentation> clone() const = 0;
    virtual ~AbstractRepresentation() = default;
};

class XYZVectorRepresentation : public AbstractRepresentation {
public:
    float x = 0.f;
    float y = 0.f;
    float z = 0.f;

    XYZVectorRepresentation() = default;
    XYZVectorRepresentation(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    RepresentationType type() const override { return RepresentationType::XYZ; }
    std::unique_ptr<AbstractRepresentation> clone() const override {
        ON_DEBUG(printf("cloning this one -> %p\n", this);
        printf("x = %f | y = %f | z = %f |\n", x, y, z));
        return std::make_unique<XYZVectorRepresentation>(*this);
    }

public: // getters && setters
    float getX() const {
        return x;
    }

    float getY() const {
        return y;
    }

    float getZ() const {
        return z;
    }

    void setX(float newX) {
        x = newX;
    }

    void setY(float newY) {
        y = newY;
    }

    void setZ(float newZ) {
        z = newZ;
    }
};

class PhiVectorRepresentation : public AbstractRepresentation {
public:
    float length = 0.f;
    float phi = 0.f;
    float theta = 0.f;

    PhiVectorRepresentation() = default;
    PhiVectorRepresentation(float length_, float phi_, float theta_)
        : length(length_), phi(phi_), theta(theta_) {}

    RepresentationType type() const override { return RepresentationType::Phi; }

    std::unique_ptr<AbstractRepresentation> clone() const override {
        ON_DEBUG(printf("cloning this one -> %p\n", this);
        printf("length = %f | phi = %f | theta = %f |\n", length, phi, theta));
        return std::make_unique<PhiVectorRepresentation>(*this);
    }
public: // getters && setters
    float getLength() const {
        return length;
    }

    float getPhi() const {
        return phi;
    }

    float getTheta() const {
        return theta;
    }

    void setPhi(float newPhi) {
        ON_DEBUG(printf("SETTING PHI FROM %f to %f in %p\n", phi, newPhi, this));
        phi = newPhi;
    }

    void setLength(float newLength) {
        length = newLength;
    } 

    void setTheta(float newTheta) {
        ON_DEBUG(printf("SETTING THETA FROM %f to %f in %p\n", theta, newTheta, this));
        theta = newTheta;
    }
};


inline PhiVectorRepresentation toPhi(const XYZVectorRepresentation& v) {
    float length = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    float theta = (length > 0.f) ? std::acos(v.z / length) : 0.f;
    float phi = std::atan2(v.y, v.x);
    return PhiVectorRepresentation{length, phi, theta};
}

inline XYZVectorRepresentation toXYZ(const PhiVectorRepresentation& v) {
    float x = v.length * std::sin(v.theta) * std::cos(v.phi);
    float y = v.length * std::sin(v.theta) * std::sin(v.phi);
    float z = v.length * std::cos(v.theta);
    return XYZVectorRepresentation{x, y, z};
}

} // namespace Graphics