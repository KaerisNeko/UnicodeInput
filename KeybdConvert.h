#pragma once

#include <Windows.h>
#include <strsafe.h>
#include "Intr/Intr.h"

Intr::istring ArrayToStr(WORD* arr, int cnt);
BYTE VKToNum(WPARAM wParam);
