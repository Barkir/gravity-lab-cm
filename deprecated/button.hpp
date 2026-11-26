#pragma once

#include "object.hpp"
#include <raylib.h>
#include "vec.hpp"
#include <functional>

namespace Graphics {

enum class drawFromMode {
    TOP_LEFT,
    TOP_RIGHT,
    BOT_LEFT,
    BOT_RIGHT,
    CENTER,
    BOT_CENTER,
    TOP_CENTER
};

class Button : public Object {

using actionType = std::function<void()>;

private:
    Color clr;
    Vector buttonVec; 
    drawFromMode mode = drawFromMode::TOP_LEFT;

    float width = 50;
    float height = 50;

    actionType action;
    bool hasAction = false;
    void help_draw_fill_rec(float coordX, float coordY, float w, float h, Color clr) const;
    Vector2 anchorOffset(float w, float h) const;

public: // constructors

    Button(Color clr, Vector buttonVec, int width, int height, actionType action) : clr(clr), buttonVec(buttonVec), 
                                                                                    width(width), height(height), action(action), hasAction(true) {}
    Button(Color clr, Vector buttonVec, int width, int height) : clr(clr), buttonVec(buttonVec),
                                                                width(width), height(height) {}
    Button(Color clr, Vector buttonVec) : clr(clr), buttonVec(buttonVec) {}
    Button(Color clr, Vector buttonVec, actionType action) : clr(clr), buttonVec(buttonVec), action(action), hasAction(true) {}
public: // getters && setters
    Color getColor() const {
        return clr;
    }

    float getWidth() const {
        return width;
    }

    float getHeigth() const {
        return height;
    }

    actionType getAction() {
        return action;
    }

    void setAction(actionType newAction) {
        action = newAction;
        hasAction = true;
    }
    void setWidth(float newWidth) {
        width = newWidth;
    }

    void setHeight(float newHeight) {
        height = newHeight;
    }
    const Vector& getVector() const {
        return buttonVec;
    }

    void setColor(Color clr_) {
        clr = clr_;
    }

public: // methods
    bool isClicked() const;
    void update();
    void draw(Color clr, ScreenObjects& screen) const override;
    void draw(ScreenObjects& screen) const;
    void drawOnMiniMap(Color clr, const MiniMap& minimap, ScreenObjects& screen) const;
    void onEvent(const Event& e) override {}
};
}