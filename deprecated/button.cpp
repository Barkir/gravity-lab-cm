#include "GUI/button.hpp"
#include "screenObj.hpp"
#include "minimap.hpp"

using namespace Graphics;

Vector2 Button::anchorOffset(float w, float h) const {
    switch (mode) {
        case drawFromMode::TOP_LEFT:    return {0.f, 0.f};
        case drawFromMode::TOP_RIGHT:   return {-w, 0.f};
        case drawFromMode::BOT_LEFT:    return {0.f, -h};
        case drawFromMode::BOT_RIGHT:   return {-w, -h};
        case drawFromMode::CENTER:      return {-w / 2.f, -h / 2.f};
        case drawFromMode::BOT_CENTER:  return {-w / 2.f, -h};
        case drawFromMode::TOP_CENTER:  return {-w / 2.f, 0.f};
    }
    return {0.f, 0.f};
}

void Button::help_draw_fill_rec(float coordX, float coordY, float w, float h, Color clr) const {
    // filled interior
    DrawRectangleV({coordX, coordY}, {w, h}, clr);

    // 1st horizontal line
    DrawLineEx( {coordX, coordY},          // start
                {coordX + w, coordY},      // end
                3.f, clr);
    // 1st vertical line
    DrawLineEx( {coordX, coordY},          // start
                {coordX, coordY + h},      // end
                3.f, clr);
    // 2nd horizontal line
    DrawLineEx( {coordX, coordY + h},      // start
                {coordX + w, coordY + h},  // end
                3.f, clr);
    // 2nd vertical line
    DrawLineEx( {coordX + w, coordY},      // start
                {coordX + w, coordY + h},  // end
                3.f, clr);
}

void Button::update() {
    if (isClicked() && hasAction) {
        action();
    }
}

bool Button::isClicked() const {
    Rectangle rect = {
        buttonVec.getX(),
        buttonVec.getY(),
        width, height
    };

    return CheckCollisionPointRec(GetMousePosition(), rect)
        && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

}

void Button::draw(ScreenObjects& screen) const {
    draw(clr, screen);
}
void Button::draw(Color clr, ScreenObjects& screen) const {
    float x = buttonVec.getX();
    float y = buttonVec.getY();

    Color shade = {clr.r, clr.g, clr.b, static_cast<unsigned char>(clr.a / 2)};
    // help_draw_fill_rec(x-7, y-7, width, height, bord); // shade
    help_draw_fill_rec(x-3, y-3, width, height, shade); // shade
    help_draw_fill_rec(x, y, width, height, clr);


    ON_DEBUG(printf("Button drawn at X: %f, Y: %f, W: %f, H: %f\n", coordX, coordY, w, h));

    screen.addDrawn(*this, clr);
}

void Button::drawOnMiniMap(Color clr, const MiniMap& minimap, ScreenObjects& screen) const {
}