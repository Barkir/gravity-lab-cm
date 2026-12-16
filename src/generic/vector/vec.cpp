#include <cassert>
#include <cmath>
#include <cstdlib>
#include <iostream>

#include "vector/vec.hpp"

#ifdef DBGDGB
#define ON_DEBUG(cmd) cmd
#else
#define ON_DEBUG(cmd) 
#endif

using namespace HUIGOVNO;

namespace {
float clamp_val(float val, float min, float max) {
    val = std::min(max, val);
    val = std::max(min, val);
    return val;
}
}

void HUIGOVNO::operator+=(Vector& vec1, const Vector& vec2) {
    auto x = vec1.getX(); auto xAdd = vec2.getX();
    auto y = vec1.getY(); auto yAdd = vec2.getY();
    auto z = vec1.getZ(); auto zAdd = vec2.getZ();
    vec1.setX(x + xAdd); vec1.setY(y + yAdd); vec1.setZ(z + zAdd);
}
void HUIGOVNO::operator/=(Vector& vec, float val) {
    auto x = vec.getX();
    auto y = vec.getY();
    auto z = vec.getZ();

    vec.setX(x /= val); 
    vec.setY(y /= val); 
    vec.setZ(z /= val);
}
void HUIGOVNO::operator*= (Vector& vec1, float num) {
    auto x = vec1.getX();
    auto y = vec1.getY(); 
    auto z = vec1.getZ(); 
    vec1.setX(x * num); vec1.setY(y * num); vec1.setZ(z * num);
}

void HUIGOVNO::operator+=(Vector& vec1, const Vector&& vec2) {
    auto x = vec1.getX(); auto xAdd = vec2.getX();
    auto y = vec1.getY(); auto yAdd = vec2.getY();
    auto z = vec1.getZ(); auto zAdd = vec2.getZ();
    vec1.setX(x + xAdd); vec1.setY(y + yAdd); vec1.setZ(z + zAdd);
}

void HUIGOVNO::operator+=(Vector& vec1, float num) {
    auto x = vec1.getX();
    auto y = vec1.getY(); 
    auto z = vec1.getZ(); 
    vec1.setX(x + num); vec1.setY(y + num); vec1.setZ(z + num);
}
Vector HUIGOVNO::operator+(const Vector& vec1, const Vector& vec2) {
    Vector result = vec1;   
    result += vec2;        
    return result;
}

Vector HUIGOVNO::operator*(const Vector& vec, float num) {
    Vector vec2 = vec;
    vec2 *= num;
    return vec2;
}

Vector HUIGOVNO::operator/(const Vector& vec, float num) {
    Vector vec2 = vec;
    vec2 /= num;
    return vec2;
}

Vector HUIGOVNO::operator/(Vector&& vec, float num) {
    Vector vec2 = vec;
    vec2 /= num;
    return vec2;
}


Vector HUIGOVNO::operator*(Vector&& vec, float num) {
    Vector vec2 = vec;
    vec2 *= num;
    return vec2;
}
void HUIGOVNO::operator-=(Vector& vec1, const Vector& vec2) {
    auto x = vec1.getX(); auto xSub = vec2.getX();
    auto y = vec1.getY(); auto ySub = vec2.getY();
    auto z = vec1.getZ(); auto zSub = vec2.getZ();
    vec1.setX(x - xSub); vec1.setY(y - ySub); vec1.setZ(z - zSub);
}

Vector HUIGOVNO::operator-(const Vector& vec1, const Vector& vec2) {
    Vector result = vec1;
    result -= vec2;
    return result;
}

Vector HUIGOVNO::operator+(const Vector& vec1, const Vector&& vec2) {
    Vector result = vec1;   
    result += vec2;        
    return result;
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

Vector Vector::clamp(float min, float max) {
    auto x = getX();
    auto y = getY();
    auto z = getZ(); 
    return Vector(clamp_val(x, min, max), clamp_val(y, min, max), clamp_val(z, min, max));
}

