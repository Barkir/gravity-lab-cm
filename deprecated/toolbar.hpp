#pragma once 

#include "button.hpp"
#include "vec.hpp"
#include "object.hpp"
#include "screenObj.hpp"
#include <raylib.h>
#include <vector>

namespace Graphics {

enum class ToolBarMode {
    HORIZONTAL,
    VERTICAL
};

class ToolBar : public Object {
    Vector pos; // top left corner
    Color clr;
    size_t numButtons;
    float width;
    float height;
    enum ToolBarMode mode = ToolBarMode::VERTICAL;
    std::vector<Button> buttons;

private: // cached fields
    float singleButtonWidth;
    float singleButtonHeight;
public:
    ToolBar(Vector pos, Color clr, size_t numButtons, float width, float height, ToolBarMode mode=ToolBarMode::VERTICAL);
    void draw(Color clr, ScreenObjects& screen) const override;
    void draw(ScreenObjects& screen) const;
    void onEvent(const Event& e) override {}
    void assignColorToButtonN(Color clr, int i);
    

public: // getters && setters
};

}