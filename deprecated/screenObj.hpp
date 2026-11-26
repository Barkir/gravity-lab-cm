#pragma once

#include <iostream>
#include <vector>
#include "vec.hpp"
#include "misc/minimap.hpp"
#include "primitives/sphere.hpp"
#include <raylib.h>
#include "light.hpp"
#include <type_traits>
#include "button.hpp"

// this class is a container
// for all the objects that were drawn
// on the screen

// so, if an object has a method 'draw'
// it must have a pointer to such object
// and also it must send this to a pointet

#ifdef DBGDGB
#define ON_DEBUG(cmd) cmd
#else
#define ON_DEBUG(cmd) 
#endif
namespace Graphics {

// forward declaration
class CoordinateSystem;

enum class DrawKind {
    Line,
    Arrow,
    Sphere
};

namespace {

template<typename T>
DrawKind getKindByType() {
    if constexpr(std::is_same_v<T, Vector>) {
        return DrawKind::Line;
    }

    if constexpr(std::is_same_v<T, Sphere>) {
        return DrawKind::Sphere;
    }
}

}

struct virtualObjInfo {
private:
    const Object& obj;
    const CoordinateSystem coord;
    Color clr;
public: 
    virtualObjInfo(const Object& obj, CoordinateSystem& coord, Color clr) : obj(obj), coord(coord), clr(clr) {}
    virtualObjInfo(const Object& obj, Color clr) : obj(obj), clr(clr) {}
    virtualObjInfo(const Object& obj, CoordinateSystem& coord) : obj(obj), coord(coord) {}  

    const Object& getObj() const {
        return obj;
    }
};

template<typename OBJ_T>
struct objFullInfo {
private:
    const OBJ_T& obj;
    const CoordinateSystem coord;
    Color clr;
    DrawKind kind;


public:
    objFullInfo(const OBJ_T& obj, CoordinateSystem& coord, Color clr)
        : obj(obj),
          coord(coord),
          clr(clr),
          kind(getKindByType<OBJ_T>()) {}

    objFullInfo(const OBJ_T& obj, Color clr)
        : obj(obj),
          clr(clr),
          kind(getKindByType<OBJ_T>()) {}
public: // getters && setters
    const Vector& getVector() const {
        if (std::is_same_v<OBJ_T, Vector>) {
            return obj;
        }
    }

    const Sphere& getSphere() const {
        if (std::is_same_v<OBJ_T, Sphere>) {
            return obj;
        }
    }
    Color getColor() const {
        return clr;
    }

    const CoordinateSystem& getCSystem() const {
        return coord;
    }

    DrawKind getKind() const {
        return kind;
    }
};

class ScreenObjects {
private:
    mutable std::vector<Light*> placedLight;
    std::vector<objFullInfo<Vector>> drawnObj;
    std::vector<objFullInfo<Sphere>> drawnSphere;

    // this is the structure that will be used in future
    // for now just leave Vectors and Spheres in older api, cuz im lazy to fix this tbh
    std::vector<virtualObjInfo> drawnVirtualObj;
    MiniMap map;

public:

    std::vector<Light*>& getPlacedLight() {
        return placedLight;
    }
    // TODO: the map is created unconditionally here
    // need to separate it in another function (e.g : addMiniMap)
    ScreenObjects(float screenWidth, float screenHeight) : map(screenWidth, screenHeight) {

        drawnObj.reserve(50);
    }

    void addMiniMap() {
    }

    void addDrawn(const Button& butt, CoordinateSystem& coord, Color clr) {
        virtualObjInfo info(butt, coord, clr);
        drawnVirtualObj.push_back(info);
    }

    void addDrawn(const Button& butt, Color clr) {
        virtualObjInfo info(butt, clr);
        drawnVirtualObj.push_back(info);
    }

    void addDrawn(const Vector& vec, CoordinateSystem& coord, Color& clr) {
        objFullInfo info(vec, coord, clr);
        drawnObj.push_back(info);
    }

    void addDrawn(const Sphere& sphere, Color& clr) {
        objFullInfo info(sphere, clr);
        drawnSphere.push_back(info);
    }

    // consider it as an absoulte coordinate system
    // with xOrigin and yOrigin at (0, 0)
    void addDrawn(const Vector& vec, Color& clr) {
        objFullInfo info(vec, clr);
        drawnObj.push_back(info);
    }

    void addPlaced(Light* light) const {
        placedLight.push_back(light);
    }
    void updateMinimap() {
        map.drawMapRectangle();
        for (auto obj : drawnObj) {
            ON_DEBUG(std::cout << "drawing vector on minimap!!!\n");
            if (obj.getKind() == DrawKind::Arrow) {
                const Vector& vec = obj.getVector();
                vec.drawArrow(obj.getColor(), map, *this);
            } else if (obj.getKind() == DrawKind::Line){
                const Vector& vec = obj.getVector();
                vec.drawLine(obj.getColor(), map, *this);
            }
        }
        for (auto obj : drawnSphere) {
            if (obj.getKind() == DrawKind::Sphere) {
                const Sphere& sphere = obj.getSphere();
                ON_DEBUG(std::cout << "got some sphere !!!\n");
                sphere.drawOnMinimap(obj.getColor(), map, *this);
            }
        } 

    }

};

}