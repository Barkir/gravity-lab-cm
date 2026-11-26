#pragma once

#include <raylib.h>
#include "object.hpp"
#include "vec.hpp"
#include "event.hpp"

namespace Graphics {

class Square : public Object {
private:
    Vector pos; // top-left corner
    float side;

public:
    static constexpr float DEFAULT_SIDE = 5.f;

public: // constructors
    Square(Vector pos, float side = DEFAULT_SIDE)
        : pos(pos), side(side) {}

public: // getters & setters
    const Vector& getPos() const {
        return pos;
    }

    float getSide() const {
        return side;
    }

    void move(Vector& vec) {
        pos = vec;
    }

public: // methods
    void draw(Color clr, ScreenObjects& screen) const override;
    void onEvent(const Event& e) override {}
};

}
