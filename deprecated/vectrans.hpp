#pragma once

#include "SDK/Utils/Vec2f.hpp"
#include "vec.hpp"


using namespace Graphics;

class VectorTranslation {
    static Vector toStandardVector(Vec2f& vec) {
        Vector vec2return(vec.x(), vec.y());
        return vec2return;
    }
    static Vec2f toVec2f(Vector& vec) {
        Vec2f vec2return (vec.getX(), vec.getY());
        return vec2return;
    }
};