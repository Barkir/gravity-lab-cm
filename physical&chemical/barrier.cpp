#include "barrier.hpp"
#include "screenObj.hpp"

using namespace Graphics;

void Barrier::draw(Color clr, ScreenObjects& screen) const {
    Color shade = {clr.r, clr.g, clr.b, static_cast<unsigned char>(clr.a / 2)};
    DrawRectangleV({pos.getX() - 2, pos.getY() - 2}, {width, height}, shade); // shade
    DrawRectangleV({pos.getX(), pos.getY()}, {width, height}, clr);
}
