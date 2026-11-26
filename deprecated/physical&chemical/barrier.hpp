#pragma once

#include <raylib.h>
#include "object.hpp"
#include "vec.hpp"

namespace Graphics {
class Barrier : public Object {
private:
    Vector pos; // top left corner
    float width;
    float height;
    float elasticity = 1.f;

public: // constructors
    Barrier(Vector pos, float width, float height)
        : pos(pos), width(width), height(height) {}

    Barrier(Vector pos, float width, float height, float elasticity)
        : pos(pos), width(width), height(height), elasticity(elasticity) {}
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

    float getElasticity() const {
        return elasticity;
    }

    void setElasticity(float el) {
        elasticity = el;
    } 
public: 
    Vector getVerticalVec() const {
        Vector posWidth = pos + Vector(pos.getX() + width, 0);
        ON_DEBUG(printf("width = %.1f, height = %.1f\n", width, height);
        printf("POS: x = %.1f, y = %.1f | length = %.1f\n", pos.getX(), pos.getY(), pos.getLength());)
        return posWidth - pos;
    }

    Vector getHorizontalVec() const {
        Vector posHeight = pos + Vector(0, pos.getY() + height);
        ON_DEBUG(printf("width = %.1f, height = %.1f\n", width, height);
        printf("POS: x = %.1f, y = %.1f | length = %.1f\n", pos.getX(), pos.getY(), pos.getLength()));
        return posHeight - pos;
    }
public: // methods
    void draw(Color clr, ScreenObjects& screen) const override;
    void onEvent(const Event& e) override {}
};

}
