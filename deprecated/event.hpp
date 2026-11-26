#pragma once 

namespace Graphics {

enum class EventType {
    MOUSE_LEFT_BUTTON_CLICK,
    MOUSE_RIGHT_BUTTON_CLICK
};

class Event {
    EventType t;


public:
    Event(EventType t) : t(t) {}

};

}