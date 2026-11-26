#pragma once

#include <raylib.h>

namespace Graphics {
class ScreenObjects; 
class Event;

class Object {
    public:
        virtual void draw(Color clr, ScreenObjects& screen) const = 0;
        virtual void onEvent(const Event& e) = 0;
        virtual void render() {};       

        virtual ~Object() = default;

};
}