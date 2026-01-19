#include "KeybdConvert.h"

Intr::istring ArrayToStr(WORD* arr, int cnt)
{
    Intr::istring str;
    WCHAR strbuf[12];

    for (int i = 0; i < cnt; i++)
    {
        HRESULT hres = StringCbPrintfW(strbuf, sizeof(strbuf), L"0x%X", arr[i]);
        if (!SUCCEEDED(hres))
        {
            return Intr::istring();
        }

        str += strbuf;
        if (i < cnt - 1)
        {
            str += L", ";
        }
    }
    return str;
}

BYTE VKToNum(WPARAM wParam)
{
    if (wParam >= 0x30 && wParam <= 0x39)
    {
        return wParam - 0x30;
    }
    if (wParam >= 0x41 && wParam <= 0x46)
    {
        return wParam - 0x41 + 10;
    }
    if (wParam >= VK_NUMPAD0 && wParam <= VK_NUMPAD9)
    {
        return wParam - VK_NUMPAD0;
    }
    return 0;
}
