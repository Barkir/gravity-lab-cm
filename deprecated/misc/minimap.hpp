#pragma once

#include <raylib.h>
#include "coordinate.hpp"

#ifdef DBGDGB
#define ON_DEBUG(cmd) cmd
#else
#define ON_DEBUG(cmd) 
#endif
namespace Graphics {

class MiniMap {
private:
    float mainScreenWidth;
    float mainScreenHeight;
    float scale = 0.2f;
    Color clr = {0, 0, 0, 255};

    CoordinateSystem localCoord;
private:
    void help_draw_rec(float w, float h) const {
        auto coordX = localCoord.getX();
        auto coordY = localCoord.getY();

        // 1st horizontal line
        DrawLineEx( {coordX, coordY}, // start 
                    {coordX + w, coordY},  // end
                    3.f, clr); 
        // 1st vertical line
        DrawLineEx( {coordX, coordY}, // start
                    {coordX, coordY + h}, // end 
                    3.f, clr);
        // 2nd horizontal line
        DrawLineEx( {coordX, coordY + h}, // start
                    {coordX + w, coordY + h}, // end
                    3.f, clr); 

        DrawLineEx( {coordX + w, coordY}, // start
                    {coordX + w, coordY + h}, // end,
                    3.f, clr);

        
    }
public:
    MiniMap(float screenWidth, float screenHeight) : mainScreenWidth(screenWidth), mainScreenHeight(screenHeight),
                                                 localCoord(screenWidth * ((1/scale) - 1)*scale, 0.f, scale) {
    }

    void drawMapRectangle() {
        help_draw_rec(mainScreenWidth * scale, mainScreenHeight * scale);
    }

    const CoordinateSystem& getCoordinateSystem() const {
        return localCoord;
    }

};

}