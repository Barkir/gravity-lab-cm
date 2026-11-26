#pragma once

#include <raylib.h>
#include "object.hpp"
#include "vec.hpp"

namespace Graphics {
class Circle : public Object {
private:
    Vector center;
    float radius;

public:
    static constexpr float DEFAULT_RADIUS = 5.f;

public: // constructors
    Circle(Vector center, float radius = DEFAULT_RADIUS)
        : center(center), radius(radius) {}

public: // getters & setters
    const Vector& getCenter() const {
        return center;
    }

    float getRadius() const {
        return radius;
    }

    void moveCenter(Vector& vec) {
        center = vec;
    }

public: // methods
    void draw(Color clr, ScreenObjects& screen) const override;
    void onEvent(const Event& e) override {}
};

}
