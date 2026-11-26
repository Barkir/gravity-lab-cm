#pragma once

#include "interface/IObject.hpp"
#include "generic/vector/vec.hpp"
#include <SFML/Graphics/Color.hpp>

namespace HUIGOVNO {
class Circle : public IObject {
private:
    ::HUIGOVNO::Vector pos;
    ::sf::Color clr;

public:
    void draw() const;

public: // static methods
    static void genericDraw(Vector pos, double radius) const;
};
}