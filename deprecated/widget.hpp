
#pragma once

#include <raylib.h>
#include "object.hpp"

namespace Graphics {
class ScreenObjects; 
class Event;

class Widget : public Object {
    public:
        virtual void draw(Color clr, ScreenObjects& screen) const = 0;
        virtual void onEvent(const Event& e) = 0;
        
        virtual ~Widget() = default;

};
}