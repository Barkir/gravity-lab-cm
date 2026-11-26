
#pragma once

#include <raylib.h>
#include "object.hpp"
#include "vec.hpp"

namespace Graphics {

class Rectangle : public Object {
private:
    Vector pos; // top-left corner
    float width;
    float height;

public:

public: // constructors
    Rectangle(Vector pos, float width, float height)
        : pos(pos), width(width), height(height) {}

public: // getters & setters
    const Vector& getPos() const {
        return pos;
    }

    float getWidth() const {
        return width;
    }

    float getHeight() const {
        return height;
    }

    void move(Vector& vec) {
        pos = vec;
    }

public: // methods
    void draw(Color clr, ScreenObjects& screen) const override;
    void onEvent(const Event& e) override {}
};

}
