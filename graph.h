#pragma once
#include <Windows.h>

int GetStrWidth(HWND hwnd, HFONT hFont, LPCWSTR str, int len);

void SetWindowSize(HWND hwnd, int x, int y);
