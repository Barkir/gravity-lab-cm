#pragma once
#include <raylib.h>
#include "vec.hpp"
#include "object.hpp"

#ifdef DBGDGB
#define ON_DEBUG(cmd) cmd
#else
#define ON_DEBUG(cmd) 
#endif
namespace Graphics {

class Sphere : public Object {
private:
    Vector center;
    float radius;
    Color clr;

public:
    Sphere(Vector& center, float radius)
        : center(center), radius(radius), clr(clr) {}

    Sphere(const Sphere& old) : center(old.getCenter()), radius(old.getRadius()),
                                clr(old.getColor()) {}

public: // getters & setters
    const Vector& getCenter() const {
        return center;
    }

    void moveCenter(Vector& vec) {
        center = vec;
    }
    float getX() const {
        return center.getXOrigin() + center.getX();
    }

    float getY() const {
        return center.getYOrigin() + center.getY();
    }

    float getRadius() const {
        return radius;
    }

    Color getColor() const {
        return clr;
    }

    void setColor(Color clr_) {
        clr = clr_;
    }

    void setRadius(float radius_) {
        radius = radius_;
    }

public:
    void drawOnMinimap(Color clr, const MiniMap& map, ScreenObjects& screen) const;
    void draw(Color clr, ScreenObjects& screen) const override;
    void onEvent(const Event& e) override {}

private: // helper functions
         // TODO: of course this decision can be optimized
    bool is_in_circle(float x, float y) const {
        return (x * x + y * y) - (radius * radius) < 10e-4;
    }

    Color count_clr(Vector normalVec, Color baseColor, ScreenObjects& screen) const;
};

}