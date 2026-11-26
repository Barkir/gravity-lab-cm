#include "toolbar.hpp"

using namespace Graphics;
ToolBar::ToolBar(Vector pos, Color clr,
                 size_t numButtons, float width, float height,
                 ToolBarMode mode)
    : pos(pos), clr(clr),
      numButtons(numButtons), width(width), height(height),
      mode(mode)
{
    if (numButtons == 0)
        return;

    buttons.reserve(numButtons);

    constexpr float spacing = 8.0f;

    const float startX = pos.getX();
    const float startY = pos.getY();
    const float count = static_cast<float>(numButtons);
    const float totalSpacing = spacing * (count - 1);

    switch (mode) {
        case ToolBarMode::VERTICAL: {
            singleButtonWidth = width;
            singleButtonHeight = (height - totalSpacing) / count;

            for (size_t i = 0; i < numButtons; ++i) {
                float y = startY +
                    static_cast<float>(i) * (singleButtonHeight + spacing);

                buttons.emplace_back(
                    clr, Vector(startX, y),
                    singleButtonWidth, singleButtonHeight
                );
            }
            break;
        }

        case ToolBarMode::HORIZONTAL: {
            singleButtonWidth = (width - totalSpacing) / count;
            singleButtonHeight = height;

            for (size_t i = 0; i < numButtons; ++i) {
                float x = startX +
                    static_cast<float>(i) * (singleButtonWidth + spacing);

                buttons.emplace_back(
                    clr, Vector(x, startY),
                    singleButtonWidth, singleButtonHeight
                );
            }
            break;
        }
    }
}

void ToolBar::draw(Color clr, ScreenObjects& screen) const {
    for (auto button : buttons) {
        button.draw(clr, screen);
    }
}

void ToolBar::draw(ScreenObjects& screen) const {
    for (auto button : buttons) {
        button.draw(button.getColor(), screen);
    }
}

void ToolBar::assignColorToButtonN(Color clr, int i) {
    auto& button = buttons[i];
    button.setColor(clr);
}