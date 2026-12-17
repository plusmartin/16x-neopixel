#ifndef DIAG_H
#define DIAG_H

#include "display.h"

// Static mapping test pattern (GET /api/mode?name=diag).
// Each 8x8 panel: background color = panel row (red, green, blue, yellow from top),
// white number 0..15 in reading order, bright white pixel in its top-left corner.
// A correct display reads 0 1 2 3 / 4 5 6 7 / 8 9 10 11 / 12 13 14 15, digits upright.
inline void drawDiagPattern()
{
    static const uint8_t DIG[10][5] = {   // 3x5 digits, bit2 = left column
        {7,5,5,5,7},{2,6,2,2,7},{7,1,7,4,7},{7,1,7,1,7},{5,5,7,1,1},
        {7,4,7,1,7},{7,4,7,5,7},{7,1,1,1,1},{7,5,7,5,7},{7,5,7,1,7}};
    static const CRGB ROW[4] = {CRGB(40,0,0), CRGB(0,40,0), CRGB(0,0,50), CRGB(35,30,0)};
    clear();
    for (int py = 0; py < PANELS_Y; py++)
        for (int px = 0; px < PANELS_X; px++) {
            int ox = px * PANEL_W, oy = py * PANEL_H, n = py * PANELS_X + px;
            fillRect(ox, oy, PANEL_W, PANEL_H, ROW[py]);
            int digits[2] = {n / 10, n % 10};
            int count = n < 10 ? 1 : 2;
            int x0 = ox + (count == 1 ? 3 : 1);
            for (int d = 0; d < count; d++)
                for (int r = 0; r < 5; r++)
                    for (int c = 0; c < 3; c++)
                        if (DIG[digits[count == 1 ? 1 : d]][r] & (4 >> c))
                            setPixel(x0 + d * 4 + c, oy + 2 + r, CRGB(120, 120, 120));
            setPixel(ox, oy, CRGB(255, 255, 255));
        }
    show();
}

#endif
