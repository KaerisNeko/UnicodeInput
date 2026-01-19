#include "graph.h"

int GetStrWidth(HWND hwnd, HFONT hFont, LPCWSTR str, int len)
{
    HDC hdc = GetDC(hwnd);
    SelectObject(hdc, hFont);
    SIZE textSize;
    GetTextExtentPoint32W(hdc, str, len, &textSize);
    ReleaseDC(hwnd, hdc);

    return textSize.cx;
}

void SetWindowSize(HWND hwnd, int x, int y)
{
    SetWindowPos(
        hwnd, nullptr, 0, 0, x, y,
        SWP_NOMOVE | SWP_NOOWNERZORDER | SWP_NOZORDER
    );
}
