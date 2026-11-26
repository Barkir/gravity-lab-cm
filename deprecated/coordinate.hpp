#pragma once

#include <iostream>
#include <assert.h>
#include <raylib.h>
#include "vec.hpp"
#include <functional>
#include "primitives/sphere.hpp"
#include "GUI/button.hpp"

#ifdef DBGDGB
#define ON_DEBUG(cmd) cmd
#else
#define ON_DEBUG(cmd) 
#endif

namespace Graphics {

class CoordinateSystem {
private:
    Vector origin;
    Color clr = {0, 0, 0, 255};
    float scale = 1;



public: // constructors

    // default constructor means: World coordinate system
    CoordinateSystem() : origin(0, 0) {}

    // those are local coordinate systems
    CoordinateSystem(Vector& origin, float scale) : origin(origin.getX(), origin.getY()), 
                                                  scale(scale) {}

    CoordinateSystem(Vector& origin) : origin(origin.getX(), origin.getY()) {}
    CoordinateSystem(float x, float y, float scale) : origin(x, y), scale(scale) {}
    CoordinateSystem(float x, float y) : origin(x, y) {}


public: // transform for vector

    Button transform(const Button& button) {
        auto newVec = transform(button.getVector());
        Button newButton(button.getColor(), newVec);

        float newWidth = button.getWidth() * scale;
        float newHeight = button.getHeigth() * scale;

        newButton.setHeight(newHeight);
        newButton.setWidth(newWidth);
        return newButton;
    }
    Sphere transform(const Sphere& sphere) {
        auto newCenter = transform(sphere.getCenter());
        auto newRadius = sphere.getRadius() * scale;

        ON_DEBUG(printf("transformed sphere got center -> \n");
        printf("x - %f | y - %f |\n", newCenter.getX(), newCenter.getY());
        printf("xOr - %f | yOr - %f\n", newCenter.getXOrigin(), newCenter.getYOrigin()));
        Sphere newSphere(newCenter, newRadius);
        return newSphere;
    } 
    Vector transform(const Vector& vec) {
        Vector newVec(vec.getX() * scale, vec.getY() * scale);

        auto startX = origin.getX() + vec.getXOrigin() * scale;
        auto startY = origin.getY() + vec.getYOrigin() * scale;
        newVec.setOrigin(startX, startY);

        // assert(scale * scale * vec.getSquareLength() == newVec.getSquareLength());
        return newVec;
    }

    void drawAxes(float w, float h) const {
        DrawLineEx( {(float)origin.getX(), (float)origin.getY()}, // start 
                    {static_cast<float>(origin.getX() + w), (float)origin.getY()},  // end
                    3.f, clr); 
        DrawLineEx( {(float)origin.getX(), (float)origin.getY()}, // start
                    {(float)origin.getX(), static_cast<float>(origin.getY() + h)}, // end 
                    3.f, clr);
    }

public:
    float getScale() const {
        return scale;
    }
    float getX() const {
        return origin.getX();
    } 

    float getY() const {
        return origin.getY();
    }
};

}