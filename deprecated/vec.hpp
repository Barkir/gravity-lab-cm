#pragma once 

#include <cmath>
#include <raylib.h>
#include "representation/representationCache.hpp" 
#include "object.hpp"

static constexpr float STRELKA_FACTOR = 10.f; /* == VEC_LENGTH / STRELKA_LENGTH*/
static constexpr float STRELKA_THETA = 3.14 / 10.f; 

// #define DBGDGB

#ifdef DBGDGB
#define ON_DEBUG(cmd) cmd
#else
#define ON_DEBUG(cmd) 
#endif
using namespace Repr;
namespace Graphics{
// forward declaration
class CoordinateSystem;
class ScreenObjects;
class MiniMap;

class Vector :  public Object{

private:

    Color clr;
    float xOrigin = 0;
    float yOrigin = 0;
    float zOrigin = 0;

private: // some flags
    bool originSet = false;

private:  
    // representation cache
    // NOTABLE! DEFAULT representation in cache is XYZ
    RepresentationCache cache;

public: // constructors
    Vector(float x, float y) : cache(XYZVectorRepresentation(x, y, 0.f)) {}
    Vector(float x, float y, float z) : cache(XYZVectorRepresentation(x, y, z)) {}
    Vector(const Vector&) = default;
    Vector(Vector&&) = default;
    Vector& operator=(const Vector&) = default;
    Vector& operator=(Vector&&) = default;
public: // methods

    void onEvent(const Event& e) override {};
    void draw(Color clr, ScreenObjects& screen) const;
    Vector addVector(Vector& v) const;
    float dot(const Vector& v) const;
    void drawLine(Color clr, ScreenObjects& screen) const;
    void drawLine(Color clr, CoordinateSystem& coord, ScreenObjects& screen) const;
    void drawLine(Color clr, MiniMap& map, ScreenObjects& screen) const;
    void drawArrow(Color clr) const; 
    void drawArrow(Color clr, ScreenObjects& screen) const;
    void drawArrow(Color clr, CoordinateSystem& coord, ScreenObjects& screen) const;
    void drawArrow(Color clr, MiniMap& map, ScreenObjects& screen) const;

    void setPhi(float newPhi) {
        cache.setPhi(newPhi);
    }
    void rotate(float rotPhi, float rotTheta = 0.f) {
        ON_DEBUG(printf("rotating vector %p\n", this));
        float newPhi = cache.getPhi() + rotPhi;
        float newTheta = cache.getTheta() + rotTheta;
        ON_DEBUG(printf("got phi - %f and theta - %f\n", newPhi, newTheta));
        cache.setPhi(newPhi);
        cache.setTheta(newTheta);
        ON_DEBUG(printf("finished rotating it...\n"));
    }

    Vector normalize() const {
        auto length = getLength();
        auto normX = getX() / length;
        auto normY = getY() / length;
        auto normZ = getZ() / length;
        return Vector(normX, normY, normZ);
    }

public: // getters & setters
    bool hasOrigin() const {
        return originSet;
    }

    float getX() const {
        return cache.getX();
    }

    void setX(float val) {
        cache.setX(val);
    }

    void setY(float val) {
        cache.setY(val);
    }

    void setZ(float val) {
        cache.setZ(val);
    }

    float getXOrigin() const {
        return xOrigin;
    }

    float getYOrigin() const {
        return yOrigin;
    }
    
    float getZOrigin() const {
        return zOrigin;
    }

    float getY() const {
        return cache.getY();
    }

    float getZ() const {
        return cache.getZ();
    }

    float getPhi() const {
        return cache.getPhi();
    }

    float getLength() const {
        return cache.getLength();
    }

    float getTheta() const {
        return cache.getTheta();
    }

    void setOrigin(int x, int y) {
        xOrigin = x;
        yOrigin = y;
        originSet = true;
    }
    void setOrigin(Vector origin) {
        xOrigin = origin.getX();
        printf("xOrigin = %f\n", xOrigin);
        yOrigin = origin.getY();
        printf("yOrigin = %f\n", yOrigin);
        originSet = true;
    }

    float getAngleWith(const Vector& vec) const {
        float scalarProd = dot(vec);
        float cosAlpha = scalarProd / (vec.getLength() * getLength());
        return std::acos(cosAlpha);
    }
    float getSquareLength() const {
        float len = getLength();
        return len * len;
    }

    Color getColor() {
        return clr;    
    }

    void setColor(Color clr_) {
        clr = clr_;
    }

    void setColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
        clr = {r, g, b, a};
    }

    void operator->();
public:
    Vector clamp(float min, float max) {
        auto x = getX();
        auto y = getY();
        auto z = getZ();
        
        return Vector(clamp_val(x, min, max), clamp_val(y, min, max), clamp_val(z, min, max));
    }
    void operator/=(float num) {
        auto x = getX();
        auto y = getY();
        auto z = getZ();

        setX(x /= num); setY(y /= num); setZ(z /= num);
    }

private: // inner API
    void helper_draw_arrow(Color, int, int) const;
    float clamp_val(float val, float min, float max) {
        val = std::min(max, val);
        val = std::max(min, val);
        return val;
    }
};

Vector operator-(const Vector& vec1, const Vector& vec2);
void operator+=(Vector& vec1, const Vector&& vec2);
void operator-=(Vector& vec1, const Vector& vec2);
void operator+=(Vector& vec1, const Vector& vec2);
void operator+=(Vector& vec, float val);
Vector operator+(const Vector& vec1, const Vector& vec2);
Vector operator+(const Vector& vec1, const Vector&& vec2);
void operator*= (Vector& vec1, float num);
}