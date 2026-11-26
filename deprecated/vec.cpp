#include <cassert>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <raylib.h>

#include "vec.hpp"
#include "coordinate.hpp"
#include "screenObj.hpp"
#include "minimap.hpp"

#ifdef DBGDGB
#define ON_DEBUG(cmd) cmd
#else
#define ON_DEBUG(cmd) 
#endif

using namespace Graphics;


namespace Graphics {
void operator+=(Vector& vec1, const Vector& vec2) {
    auto x = vec1.getX(); auto xAdd = vec2.getX();
    auto y = vec1.getY(); auto yAdd = vec2.getY();
    auto z = vec1.getZ(); auto zAdd = vec2.getZ();
    vec1.setX(x + xAdd); vec1.setY(y + yAdd); vec1.setZ(z + zAdd);
}

void operator*= (Vector& vec1, float num) {
    auto x = vec1.getX();
    auto y = vec1.getY(); 
    auto z = vec1.getZ(); 
    vec1.setX(x * num); vec1.setY(y * num); vec1.setZ(z * num);
}

void operator+=(Vector& vec1, const Vector&& vec2) {
    auto x = vec1.getX(); auto xAdd = vec2.getX();
    auto y = vec1.getY(); auto yAdd = vec2.getY();
    auto z = vec1.getZ(); auto zAdd = vec2.getZ();
    vec1.setX(x + xAdd); vec1.setY(y + yAdd); vec1.setZ(z + zAdd);
}

void operator+=(Vector& vec1, float num) {
    auto x = vec1.getX();
    auto y = vec1.getY(); 
    auto z = vec1.getZ(); 
    vec1.setX(x + num); vec1.setY(y + num); vec1.setZ(z + num);
}
Vector operator+(const Vector& vec1, const Vector& vec2) {
    Vector result = vec1;   
    result += vec2;        
    return result;
}

void operator-=(Vector& vec1, const Vector& vec2) {
    auto x = vec1.getX(); auto xSub = vec2.getX();
    auto y = vec1.getY(); auto ySub = vec2.getY();
    auto z = vec1.getZ(); auto zSub = vec2.getZ();
    vec1.setX(x - xSub); vec1.setY(y - ySub); vec1.setZ(z - zSub);
}

Vector operator-(const Vector& vec1, const Vector& vec2) {
    Vector result = vec1;
    result -= vec2;
    return result;
}

Vector operator+(const Vector& vec1, const Vector&& vec2) {
    Vector result = vec1;   
    result += vec2;        
    return result;
}
}
void Vector::drawLine(Color clr, CoordinateSystem& coord, ScreenObjects& screen) const {
    if (!hasOrigin()) {
        ON_DEBUG(std::cout << "VECTOR GOT NO ORIGIN SET! DEFAULT IS 0, 0!\n");
    }

    auto newVec = coord.transform(*this);
    std::cout << "transformed!!!\n"; 

    std::cout << "xor: " << newVec.getXOrigin() << "\n";
    Vector2 start = {newVec.getXOrigin(), newVec.getYOrigin()};
    Vector2 end = {newVec.getXOrigin() + newVec.getX(), newVec.getYOrigin() + newVec.getY()};
    DrawLineEx(start, end, 2.f, clr);
    screen.addDrawn(*this, coord, clr);
}

void Vector::drawLine(Color clr, MiniMap& map, ScreenObjects& screen) const {
    if (!hasOrigin()) {
        ON_DEBUG(std::cout << "VECTOR GOT NO ORIGIN SET! DEFAULT IS 0, 0!\n");
    }

    auto coord = map.getCoordinateSystem();
    auto newVec = coord.transform(*this);
    std::cout << "transformed!!!\n"; 

    std::cout << "xor: " << newVec.getXOrigin() << "\n";
    Vector2 start = {newVec.getXOrigin(), newVec.getYOrigin()};
    Vector2 end = {newVec.getXOrigin() + newVec.getX(), newVec.getYOrigin() + newVec.getY()};
    DrawLineEx(start, end, 2.f, clr);
} 

void Vector::draw(Color clr, ScreenObjects& screen) const {
    if (!hasOrigin()) {
        ON_DEBUG(std::cout << "VECTOR GOT NO ORIGIN SET! DEFAULT IS 0, 0!\n");
    }

    Vector2 start = {xOrigin, yOrigin};
    Vector2 end = {xOrigin + getX(), yOrigin + getY()};
    DrawLineEx(start, end, 2.f, clr);

    helper_draw_arrow(clr, static_cast<int>(end.x), static_cast<int>(end.y));
}

void Vector::drawLine(Color clr, ScreenObjects& screen) const {
    if (!hasOrigin()) {
        ON_DEBUG(std::cout << "VECTOR GOT NO ORIGIN SET! DEFAULT IS 0, 0!\n");
    }

    Vector2 start = {xOrigin, yOrigin};
    Vector2 end = {xOrigin + getX(), yOrigin + getY()};
    DrawLineEx(start, end, 2.f, clr);
    screen.addDrawn(*this, clr);

}

void Vector::drawArrow(Color clr) const {
    if (!hasOrigin()) {
        ON_DEBUG(std::cout << "VECTOR GOT NO ORIGIN SET! DEFAULT IS 0, 0!\n");
    }

    Vector2 start = {xOrigin, yOrigin};
    Vector2 end = {xOrigin + getX(), yOrigin + getY()};
    DrawLineEx(start, end, 2.f, clr);

    helper_draw_arrow(clr, static_cast<int>(end.x), static_cast<int>(end.y));
}

void Vector::helper_draw_arrow(Color clr, int tipX, int tipY) const {
    float strelkaLength = getLength() / STRELKA_FACTOR;
    float phi = getPhi();

    Vector2 tip = {static_cast<float>(tipX), static_cast<float>(tipY)};

    Vector2 left = {
        tip.x - strelkaLength * std::cos(phi - STRELKA_THETA),
        tip.y - strelkaLength * std::sin(phi - STRELKA_THETA)
    };
    Vector2 right = {
        tip.x - strelkaLength * std::cos(phi + STRELKA_THETA),
        tip.y - strelkaLength * std::sin(phi + STRELKA_THETA)
    };

    DrawLineEx(tip, left, 2.f, clr);
    DrawLineEx(tip, right, 2.f, clr);
}

void Vector::drawArrow(Color clr, ScreenObjects& screen) const {
    drawArrow(clr);
    screen.addDrawn(*this, clr);
}

void Vector::drawArrow(Color clr, MiniMap& map, ScreenObjects& screen) const {
    if (!hasOrigin()) {
        ON_DEBUG(std::cout << "VECTOR GOT NO ORIGIN SET! DEFAULT IS 0, 0!\n");
    }

    auto coord = map.getCoordinateSystem();
    auto newVec = coord.transform(*this);

    Vector2 start = {newVec.getXOrigin(), newVec.getYOrigin()};
    Vector2 end = {newVec.getXOrigin() + newVec.getX(), newVec.getYOrigin() + newVec.getY()};
    DrawLineEx(start, end, 2.f, clr);

    newVec.helper_draw_arrow(clr, static_cast<int>(end.x), static_cast<int>(end.y));
}

void Vector::drawArrow(Color clr, CoordinateSystem& coord, ScreenObjects& screen) const {
    if (!hasOrigin()) {
        ON_DEBUG(std::cout << "VECTOR GOT NO ORIGIN SET! DEFAULT IS 0, 0!\n");
    }

    auto newVec = coord.transform(*this);

    Vector2 start = {newVec.getXOrigin(), newVec.getYOrigin()};
    Vector2 end = {newVec.getXOrigin() + newVec.getX(), newVec.getYOrigin() + newVec.getY()};
    DrawLineEx(start, end, 2.f, clr);

    newVec.helper_draw_arrow(clr, static_cast<int>(end.x), static_cast<int>(end.y));
    screen.addDrawn(*this, coord, clr);
}

void Vector::operator->() {
    drawArrow(getColor());
}


Vector Vector::addVector(Vector &v) const {

    Vector res(getX() + v.getX(), getY() + v.getY(), getZ() + v.getZ());
    if (hasOrigin()) {
        res.setOrigin(xOrigin, yOrigin);
    }
    return res;
}

float Vector::dot(const Vector& v) const {
    return v.getX() * getX() + v.getY() * getY() + v.getZ() * getZ();
}


