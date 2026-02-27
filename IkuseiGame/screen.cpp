#include "DxLib.h"
#include "screen.h"

bool mouseClick = false;

bool IsMouseIn(int x1, int y1, int x2, int y2)
{
    int mx, my;
    GetMousePoint(&mx, &my);
    return (mx >= x1 && mx <= x2 && my >= y1 && my <= y2);
}

void Mouse()
{
    static int old = 0;
    int now = GetMouseInput();
    mouseClick = (now & MOUSE_INPUT_LEFT) && !(old & MOUSE_INPUT_LEFT);
    old = now;
}

bool IsLeftClick()
{
        int button, x, y;
        return (GetMouseInputLog(&button, &x, &y) == 0)
            && (button & MOUSE_INPUT_LEFT);
}
